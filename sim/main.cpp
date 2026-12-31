#include "bdd/bdb_exporter.hpp"
#include "bdd/culinary_engine.hpp"
#include "bdd/power_scheduler.hpp"
#include "bdd/sophies_standard.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#pragma pack(push, 1)
struct BddUdpHeader {
    char magic[4];
    uint16_t seq;
    float temp_c;
    float force_n;
    float rpm_or_bar;
    float duration_sec;
};
#pragma pack(pop)

struct ToolPowerReading {
    std::string subsystem_id;
    std::string circuit_bus;
    float watts{0.0f};
};

static ToolPowerReading estimate_tool_power(const std::string& tool, const std::string& action) {
    if (action == "standby" || action == "completed_ready" || action == "e_stop_cleared") {
        return {"idle", "NONE", 45.0f};
    }
    if (tool.find("griddle") != std::string::npos || tool.find("toaster") != std::string::npos ||
        tool.find("egg_ring") != std::string::npos || tool.find("steam_deck") != std::string::npos) {
        float w = (action == "preheat" || action.find("bake") != std::string::npos ||
                   action.find("sear") != std::string::npos) ? 3200.0f : 1800.0f;
        return {"sb_griddle_deck_01", "240V_Thermal_A", w};
    }
    if (tool.find("fry") != std::string::npos) {
        float w = (action.find("crisp") != std::string::npos ||
                   action.find("pressure") != std::string::npos) ? 2800.0f : 1900.0f;
        return {"sb_fryer_suite_02", "240V_Thermal_A", w};
    }
    if (tool.find("blast_chiller") != std::string::npos || tool.find("chopper") != std::string::npos ||
        tool.find("blender") != std::string::npos || tool.find("sheeter") != std::string::npos) {
        float w = (tool.find("blast_chiller") != std::string::npos) ? 1450.0f : 1100.0f;
        return {"sb_cryo_emulsifier_03", "120V_Aux_B", w};
    }
    if (tool.find("freezer") != std::string::npos || tool.find("auger") != std::string::npos ||
        tool.find("spindle") != std::string::npos) {
        float w = (tool.find("freezer") != std::string::npos) ? 1400.0f : 650.0f;
        return {"sb_frozen_thermo_04", "120V_Aux_B", w};
    }
    if (tool.find("grinder") != std::string::npos || tool.find("tamper") != std::string::npos ||
        tool.find("grouphead") != std::string::npos || tool.find("steam_wand") != std::string::npos) {
        float w = (tool.find("grouphead") != std::string::npos ||
                   tool.find("steam_wand") != std::string::npos) ? 1850.0f : 450.0f;
        return {"sb_mccafe_pid_05", "240V_Thermal_A", w};
    }
    return {"sb_grababot_gantry_06", "120V_Aux_B", 650.0f};
}

struct QueuedStep {
    uint16_t seq{0};
    std::string recipe_id;
    bdd::ActuatorStep step;
};

struct KitchenTelemetry {
    uint16_t seq{0};
    std::string recipe{"idle"};
    std::string tool{"gripper_arm"};
    std::string action{"standby"};
    float temp_c{22.0f};
    float force_n{0.0f};
    float rpm_or_bar{0.0f};
    float duration_sec{0.0f};
    float step_elapsed{0.0f};
    uint64_t packets_received{0};

    bdd::PanelConfig panel{};
    float bus_a_240v_watts{0.0f};
    float bus_b_120v_watts{45.0f};
    float total_watts{45.0f};
    uint32_t load_shed_deferrals{0};
    std::string active_subsystem{"idle"};
    std::string active_bus{"NONE"};

    std::map<std::string, int> session_order_counts;
    char bdb_export_path[256]{"/tmp/bdd_sim_batch.bdb"};
    std::string bdb_export_status{"No .bdb exported yet in this session."};

    std::deque<std::string> event_log;
    std::deque<QueuedStep> execution_queue;
    bool step_active{false};
};

static void push_log(KitchenTelemetry& state, const std::string& line) {
    state.event_log.push_front(line);
    if (state.event_log.size() > 14) state.event_log.pop_back();
}

static void refresh_power_telemetry(KitchenTelemetry& state) {
    auto reading = estimate_tool_power(state.tool, state.action);
    state.active_subsystem = reading.subsystem_id;
    state.active_bus = reading.circuit_bus;
    if (reading.circuit_bus == "240V_Thermal_A") {
        state.bus_a_240v_watts = reading.watts;
        state.bus_b_120v_watts = 45.0f;
    } else if (reading.circuit_bus == "120V_Aux_B") {
        state.bus_a_240v_watts = 0.0f;
        state.bus_b_120v_watts = reading.watts;
    } else {
        state.bus_a_240v_watts = 0.0f;
        state.bus_b_120v_watts = 45.0f;
    }
    state.total_watts = state.bus_a_240v_watts + state.bus_b_120v_watts;
}

static void enqueue_recipe(KitchenTelemetry& state, const bdd::MenuItem& item) {
    state.session_order_counts[item.id] += 1;
    for (size_t i = 0; i < item.steps.size(); ++i) {
        state.execution_queue.push_back(QueuedStep{
            static_cast<uint16_t>(i + 1),
            item.id,
            item.steps[i]
        });
    }
    push_log(state, "[ORDER] Queued " + item.id + " (" + std::to_string(item.steps.size()) + " steps)");
}

static std::string extract_json_str(const std::string& json, const std::string& key) {
    const std::string needle = "\"" + key + "\": \"";
    auto pos = json.find(needle);
    if (pos == std::string::npos) return "unknown";
    pos += needle.size();
    auto end = json.find('"', pos);
    if (end == std::string::npos) return "unknown";
    return json.substr(pos, end - pos);
}

class UdpKitchenReceiver {
public:
    explicit UdpKitchenReceiver(uint16_t port = 5570) {
        sock_ = socket(AF_INET, SOCK_DGRAM, 0);
        int opt = 1;
        setsockopt(sock_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
        fcntl(sock_, F_SETFL, O_NONBLOCK);

        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = htonl(INADDR_ANY);
        addr.sin_port = htons(port);
        bind(sock_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    }

    ~UdpKitchenReceiver() {
        if (sock_ >= 0) close(sock_);
    }

    void poll(KitchenTelemetry& state) {
        std::array<char, 1024> buf{};
        while (true) {
            ssize_t n = recv(sock_, buf.data(), buf.size() - 1, 0);
            if (n < static_cast<ssize_t>(sizeof(BddUdpHeader))) break;

            BddUdpHeader hdr{};
            std::memcpy(&hdr, buf.data(), sizeof(BddUdpHeader));
            if (std::strncmp(hdr.magic, "BDD1", 4) != 0) continue;

            std::string meta(buf.data() + sizeof(BddUdpHeader), n - sizeof(BddUdpHeader));
            state.execution_queue.clear();
            state.step_active = false;
            state.seq = hdr.seq;
            state.temp_c = hdr.temp_c;
            state.force_n = hdr.force_n;
            state.rpm_or_bar = hdr.rpm_or_bar;
            state.duration_sec = hdr.duration_sec;
            state.step_elapsed = 0.0f;
            state.recipe = extract_json_str(meta, "recipe");
            state.tool = extract_json_str(meta, "tool");
            state.action = extract_json_str(meta, "action");
            state.packets_received++;
            if (hdr.seq == 1 && state.recipe != "unknown") {
                state.session_order_counts[state.recipe] += 1;
            }
            refresh_power_telemetry(state);

            push_log(state, "[UDP #" + std::to_string(state.seq) + "] " + state.recipe +
                            " -> " + state.tool + "." + state.action +
                            " [" + std::to_string(static_cast<int>(state.total_watts)) + "W]");
        }
    }

private:
    int sock_{-1};
};

static void update_execution_queue(KitchenTelemetry& state, float dt, float speed_multiplier) {
    if (state.step_active) {
        state.step_elapsed += dt * speed_multiplier;
        if (state.step_elapsed >= state.duration_sec) {
            state.step_active = false;
            if (state.execution_queue.empty()) {
                state.action = "completed_ready";
                state.force_n = 0.0f;
                state.rpm_or_bar = 0.0f;
                refresh_power_telemetry(state);
                push_log(state, "[DONE] Finished " + state.recipe);
            }
        }
    }

    if (!state.step_active && !state.execution_queue.empty()) {
        QueuedStep next = state.execution_queue.front();
        auto probe_power = estimate_tool_power(next.step.tool, next.step.action);
        double bus_limit = (probe_power.circuit_bus == "240V_Thermal_A")
            ? state.panel.circuit_a_240v_watts
            : state.panel.circuit_b_120v_watts;

        if (probe_power.watts > state.panel.max_total_watts || probe_power.watts > bus_limit) {
            state.load_shed_deferrals++;
            state.action = "load_shed_hold";
            refresh_power_telemetry(state);
            return;
        }

        state.execution_queue.pop_front();
        state.seq = next.seq;
        state.recipe = next.recipe_id;
        state.tool = next.step.tool;
        state.action = next.step.action;
        state.temp_c = static_cast<float>(next.step.target_temp_c);
        state.force_n = static_cast<float>(next.step.force_newtons);
        state.rpm_or_bar = static_cast<float>(next.step.rpm_or_bar);
        state.duration_sec = static_cast<float>(next.step.duration_sec);
        state.step_elapsed = 0.0f;
        state.step_active = true;
        refresh_power_telemetry(state);

        push_log(state, "[STEP " + std::to_string(state.seq) + "] " + state.recipe +
                        " -> " + state.tool + "." + state.action +
                        " (" + std::to_string(static_cast<int>(state.temp_c)) + "C, " +
                        std::to_string(static_cast<int>(state.total_watts)) + "W)");
    }
}

static void draw_box(float cx, float cy, float cz, float sx, float sy, float sz,
                     float r, float g, float b) {
    float hx = sx * 0.5f, hy = sy * 0.5f, hz = sz * 0.5f;
    glBegin(GL_QUADS);
    glColor3f(r, g, b);
    glNormal3f(0, 1, 0);
    glVertex3f(cx - hx, cy + hy, cz - hz);
    glVertex3f(cx - hx, cy + hy, cz + hz);
    glVertex3f(cx + hx, cy + hy, cz + hz);
    glVertex3f(cx + hx, cy + hy, cz - hz);

    glColor3f(r * 0.75f, g * 0.75f, b * 0.75f);
    glNormal3f(0, 0, 1);
    glVertex3f(cx - hx, cy - hy, cz + hz);
    glVertex3f(cx + hx, cy - hy, cz + hz);
    glVertex3f(cx + hx, cy + hy, cz + hz);
    glVertex3f(cx - hx, cy + hy, cz + hz);

    glNormal3f(0, 0, -1);
    glVertex3f(cx + hx, cy - hy, cz - hz);
    glVertex3f(cx - hx, cy - hy, cz - hz);
    glVertex3f(cx - hx, cy + hy, cz - hz);
    glVertex3f(cx + hx, cy + hy, cz - hz);

    glColor3f(r * 0.6f, g * 0.6f, b * 0.6f);
    glNormal3f(-1, 0, 0);
    glVertex3f(cx - hx, cy - hy, cz - hz);
    glVertex3f(cx - hx, cy - hy, cz + hz);
    glVertex3f(cx - hx, cy + hy, cz + hz);
    glVertex3f(cx - hx, cy + hy, cz - hz);

    glNormal3f(1, 0, 0);
    glVertex3f(cx + hx, cy - hy, cz + hz);
    glVertex3f(cx + hx, cy - hy, cz - hz);
    glVertex3f(cx + hx, cy + hy, cz - hz);
    glVertex3f(cx + hx, cy + hy, cz + hz);
    glEnd();
}

static float station_x_for_tool(const std::string& tool) {
    if (tool.find("griddle") != std::string::npos || tool.find("spatula") != std::string::npos ||
        tool.find("egg") != std::string::npos || tool.find("toaster") != std::string::npos ||
        tool.find("batter") != std::string::npos || tool.find("steam_deck") != std::string::npos) return -1.8f;
    if (tool.find("fry") != std::string::npos || tool.find("chopper") != std::string::npos ||
        tool.find("die") != std::string::npos || tool.find("seasoning") != std::string::npos ||
        tool.find("sheeter") != std::string::npos) return -0.6f;
    if (tool.find("freezer") != std::string::npos || tool.find("auger") != std::string::npos ||
        tool.find("spindle") != std::string::npos || tool.find("blender") != std::string::npos ||
        tool.find("blast_chiller") != std::string::npos) return 0.6f;
    if (tool.find("grinder") != std::string::npos || tool.find("tamper") != std::string::npos ||
        tool.find("grouphead") != std::string::npos || tool.find("steam_wand") != std::string::npos) return 1.8f;
    return 0.0f;
}

static void render_kitchen_scene(const KitchenTelemetry& state, float time_sec) {
    draw_box(0.0f, -0.15f, 0.0f, 5.2f, 0.3f, 1.8f, 0.42f, 0.45f, 0.48f);

    float heat_norm = std::clamp((state.temp_c - 20.0f) / 220.0f, 0.0f, 1.0f);
    float cold_norm = std::clamp((5.0f - state.temp_c) / 25.0f, 0.0f, 1.0f);

    draw_box(-1.8f, 0.05f, 0.0f, 1.0f, 0.1f, 1.1f,
             0.25f + 0.70f * heat_norm, 0.25f + 0.15f * heat_norm, 0.25f);
    draw_box(-0.6f, 0.12f, 0.0f, 0.9f, 0.24f, 1.0f,
             0.30f + 0.55f * heat_norm, 0.28f + 0.20f * heat_norm, 0.22f);
    draw_box(0.6f, 0.22f, 0.0f, 0.85f, 0.44f, 0.9f,
             0.35f - 0.15f * cold_norm, 0.45f + 0.45f * cold_norm, 0.55f + 0.45f * cold_norm);
    draw_box(1.8f, 0.25f, 0.0f, 0.85f, 0.50f, 0.9f, 0.55f, 0.22f, 0.18f);

    draw_box(0.0f, 1.55f, -0.35f, 5.0f, 0.12f, 0.12f, 0.18f, 0.20f, 0.24f);

    static float current_x = 0.0f;
    float target_x = station_x_for_tool(state.tool);
    current_x += (target_x - current_x) * 0.10f;

    draw_box(current_x, 1.48f, -0.35f, 0.34f, 0.22f, 0.26f, 0.95f, 0.65f, 0.10f);

    float press_drop = std::clamp(state.force_n / 180.0f, 0.0f, 0.45f);
    float spin_angle = (state.rpm_or_bar > 10.0f) ? (time_sec * 18.0f) : 0.0f;

    glPushMatrix();
    glTranslatef(current_x, 1.35f, -0.35f);
    glRotatef(22.0f + press_drop * 25.0f, 1.0f, 0.0f, 0.0f);
    draw_box(0.0f, -0.32f, 0.0f, 0.11f, 0.64f, 0.11f, 0.82f, 0.84f, 0.88f);

    glTranslatef(0.0f, -0.68f - press_drop * 0.25f, 0.15f);
    glRotatef(spin_angle * 57.2958f, 0.0f, 1.0f, 0.0f);
    draw_box(0.0f, 0.0f, 0.0f, 0.28f, 0.08f, 0.28f, 0.15f, 0.85f, 0.45f);
    glPopMatrix();
}

static ImVec4 load_color(float ratio) {
    if (ratio >= 0.90f) return ImVec4(0.95f, 0.22f, 0.22f, 1.0f);
    if (ratio >= 0.70f) return ImVec4(0.95f, 0.72f, 0.15f, 1.0f);
    return ImVec4(0.18f, 0.82f, 0.42f, 1.0f);
}

static void draw_wattage_gauge(const char* label, float watts, float limit_watts) {
    float ratio = (limit_watts > 0.0f) ? std::clamp(watts / limit_watts, 0.0f, 1.0f) : 0.0f;
    char overlay[96];
    std::snprintf(overlay, sizeof(overlay), "%.0f W / %.0f W (%.0f%%)", watts, limit_watts, ratio * 100.0f);
    ImGui::Text("%s", label);
    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, load_color(ratio));
    ImGui::ProgressBar(ratio, ImVec2(-1.0f, 20.0f), overlay);
    ImGui::PopStyleColor();
}

int main() {
    if (!glfwInit()) return 1;

    GLFWwindow* window = glfwCreateWindow(
        1440, 900, "BigDickDonalds & SophiesBakeries <-> GrabABot 3D Digital Twin (v1.5.0)", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 120");

    bdd::CulinaryEngine engine;
    bdd::SophiesBakeriesStandard standard;
    UdpKitchenReceiver udp(5570);
    KitchenTelemetry state;

    float yaw = 0.0f;
    float pitch = 24.0f;
    float dist = 5.4f;
    float sim_speed = 15.0f;
    char menu_search[96]{};
    double last_time = glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        double now = glfwGetTime();
        float dt = static_cast<float>(now - last_time);
        last_time = now;

        udp.poll(state);
        update_execution_queue(state, dt, sim_speed);

        int fb_w = 1440, fb_h = 900;
        glfwGetFramebufferSize(window, &fb_w, &fb_h);
        glViewport(0, 0, fb_w, fb_h);
        glEnable(GL_DEPTH_TEST);
        glClearColor(0.08f, 0.09f, 0.11f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        float aspect = (fb_h > 0) ? (static_cast<float>(fb_w) / static_cast<float>(fb_h)) : 1.6f;
        float top = std::tan(45.0f * 0.5f * 3.14159265f / 180.0f) * 0.1f;
        glFrustum(-top * aspect, top * aspect, -top, top, 0.1f, 50.0f);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glTranslatef(0.0f, -0.45f, -dist);
        glRotatef(pitch, 1.0f, 0.0f, 0.0f);
        glRotatef(yaw, 0.0f, 1.0f, 0.0f);

        render_kitchen_scene(state, static_cast<float>(now));

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowPos(ImVec2(16, 16), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(430, 440), ImGuiCond_FirstUseEver);
        ImGui::Begin("GrabABot Live Culinary Telemetry (UDP :5570)");
        ImGui::Text("Queued Steps: %zu | UDP Packets: %llu",
                    state.execution_queue.size(),
                    static_cast<unsigned long long>(state.packets_received));
        ImGui::Separator();
        ImGui::Text("Active Recipe: %s", state.recipe.c_str());
        ImGui::Text("Step Seq:      #%u", state.seq);
        ImGui::Text("Tool / Action: %s -> %s", state.tool.c_str(), state.action.c_str());
        ImGui::Text("Target Temp:   %.1f C | Force: %.1f N | RPM/Bar: %.1f",
                    state.temp_c, state.force_n, state.rpm_or_bar);

        float progress = (state.duration_sec > 0.0f)
            ? std::clamp(state.step_elapsed / state.duration_sec, 0.0f, 1.0f)
            : 0.0f;
        ImGui::ProgressBar(progress, ImVec2(-1.0f, 0.0f));
        ImGui::Text("Step Timer: %.1f / %.1f s (%.0fx speed)",
                    std::min(state.step_elapsed, state.duration_sec), state.duration_sec, sim_speed);

        ImGui::Separator();
        ImGui::SliderFloat("Sim Speed (x)", &sim_speed, 1.0f, 60.0f);
        ImGui::SliderFloat("Camera Yaw", &yaw, -180.0f, 180.0f);
        ImGui::SliderFloat("Camera Pitch", &pitch, 5.0f, 75.0f);
        ImGui::SliderFloat("Camera Zoom", &dist, 2.5f, 10.0f);
        ImGui::Separator();
        ImGui::Text("Kitchen Execution Log:");
        for (const auto& entry : state.event_log) {
            ImGui::TextWrapped("%s", entry.c_str());
        }
        ImGui::End();

        ImGui::SetNextWindowPos(ImVec2(16, 470), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(430, 340), ImGuiCond_FirstUseEver);
        ImGui::Begin("Residential Panel & Load-Shedding Gauges");
        ImGui::Text("Active Subsystem: %s (%s)", state.active_subsystem.c_str(), state.active_bus.c_str());
        ImGui::Text("Load-Shed Deferrals: %u | Breaker Status: SAFE", state.load_shed_deferrals);
        ImGui::Separator();

        draw_wattage_gauge("Total Kitchen Subpanel Load", state.total_watts, static_cast<float>(state.panel.max_total_watts));
        draw_wattage_gauge("240V Thermal Bus A (Griddle / Deck / Fryer / Espresso)",
                           state.bus_a_240v_watts, static_cast<float>(state.panel.circuit_a_240v_watts));
        draw_wattage_gauge("120V Aux Bus B (Cryo / Soft-Serve / GrabABot Gantry)",
                           state.bus_b_120v_watts, static_cast<float>(state.panel.circuit_b_120v_watts));

        ImGui::Separator();
        float max_w = static_cast<float>(state.panel.max_total_watts);
        if (ImGui::SliderFloat("Panel Budget (W)", &max_w, 1800.0f, 12000.0f)) {
            state.panel.max_total_watts = max_w;
        }
        ImGui::End();

        ImGui::SetNextWindowPos(ImVec2(960, 16), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(460, 840), ImGuiCond_FirstUseEver);
        ImGui::Begin("BigDickDonalds & SophiesBakeries Order Console");
        ImGui::Text("%zu recipes. Click one to dispatch to GrabABot:", engine.catalog().size());
        ImGui::InputTextWithHint("##menu_search", "Search recipes, chains or originals",
                                 menu_search, sizeof(menu_search));
        ImGui::BeginChild("menu", ImVec2(0.0f, 380.0f));
        const auto hits = engine.filter({"", "", menu_search});
        if (hits.empty()) ImGui::TextUnformatted("No recipes match.");
        for (const auto& chain : engine.chains()) {
            std::vector<const bdd::MenuItem*> chain_hits;
            for (const auto* item : hits) {
                if (item->chain == chain.key) chain_hits.push_back(item);
            }
            if (chain_hits.empty()) continue;
            if (menu_search[0] != '\0') ImGui::SetNextItemOpen(true);
            const std::string header = chain.name + " (" + std::to_string(chain_hits.size()) + ")###" + chain.key;
            if (!ImGui::CollapsingHeader(header.c_str())) continue;
            for (const auto* item : chain_hits) {
                char cost[16];
                std::snprintf(cost, sizeof(cost), "%.2f", item->estimated_cost_usd);
                const std::string label = item->name + " ($" + cost + ")##" + item->id;
                if (ImGui::Button(label.c_str(), ImVec2(-1.0f, 24.0f))) {
                    enqueue_recipe(state, *item);
                }
            }
        }
        ImGui::EndChild();

        ImGui::Separator();
        ImGui::Text("8-Person Family & Bakery Batches:");
        if (ImGui::Button("Batch: Smash Stack + Tallow Fries + Special Sauce", ImVec2(-1.0f, 26.0f))) {
            for (const auto& item : engine.catalog()) {
                if (item.id == "double_quarter_smash" ||
                    item.id == "tallow_shoestring_fries" ||
                    item.id == "secret_emulsion_sauce") {
                    enqueue_recipe(state, item);
                }
            }
        }
        if (ImGui::Button("Batch: Sophie's 8-Pack Croissants + Caramel Macchiato", ImVec2(-1.0f, 26.0f))) {
            for (const auto& item : engine.catalog()) {
                if (item.id == "butter_croissant_8pack" ||
                    item.id == "mccafe_caramel_macchiato") {
                    enqueue_recipe(state, item);
                }
            }
        }
        if (ImGui::Button("Emergency Stop / Clear Queue", ImVec2(-1.0f, 26.0f))) {
            state.execution_queue.clear();
            state.step_active = false;
            state.action = "e_stop_cleared";
            state.force_n = 0.0f;
            state.rpm_or_bar = 0.0f;
            refresh_power_telemetry(state);
            push_log(state, "[ESTOP] Queue cleared.");
        }

        ImGui::Separator();
        ImGui::Text("BriansDB (.bdb) Session Telemetry Persistence:");
        ImGui::Text("Session Items Recorded: %zu unique recipes", state.session_order_counts.size());
        ImGui::InputText("Archive Path", state.bdb_export_path, sizeof(state.bdb_export_path));

        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.16f, 0.52f, 0.85f, 1.0f));
        if (ImGui::Button("Export .bdb Archive (CRC32 Verified)", ImVec2(-1.0f, 32.0f))) {
            try {
                std::vector<bdd::BomOrderItem> batch_order;
                if (state.session_order_counts.empty()) {
                    batch_order.push_back({"double_quarter_smash", 1});
                } else {
                    for (const auto& [id, qty] : state.session_order_counts) {
                        batch_order.push_back({id, qty});
                    }
                }
                bdd::PowerScheduler scheduler(state.panel);
                bdd::BdbExporter::export_batch_archive(
                    state.bdb_export_path, engine, standard, scheduler, batch_order);
                state.bdb_export_status = bdd::BdbExporter::inspect_archive(state.bdb_export_path);
                push_log(state, std::string("[BDB] Exported ") + state.bdb_export_path);
            } catch (const std::exception& ex) {
                state.bdb_export_status = std::string("Export Error: ") + ex.what();
                push_log(state, state.bdb_export_status);
            }
        }
        ImGui::PopStyleColor();

        if (ImGui::Button("Reset Session Batch Counter", ImVec2(-1.0f, 24.0f))) {
            state.session_order_counts.clear();
            state.bdb_export_status = "Session batch counter cleared.";
        }
        ImGui::TextWrapped("%s", state.bdb_export_status.c_str());
        ImGui::End();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
