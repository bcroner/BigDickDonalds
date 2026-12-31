#include "bdd/power_scheduler.hpp"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace bdd {

namespace {

struct ToolPowerProfile {
    std::string subsystem_id;
    std::string circuit_bus; // "240V_Thermal_A" or "120V_Aux_B"
    double watts;
};

ToolPowerProfile map_tool_power(const std::string& tool, const std::string& action) {
    // Subsystem 1: Multi-Zone Griddle & Steam Deck (3,200 W max on 240V Circuit A)
    if (tool.find("griddle") != std::string::npos || tool.find("toaster") != std::string::npos ||
        tool.find("egg_ring") != std::string::npos || tool.find("steam_deck") != std::string::npos) {
        double w = (action == "preheat" || action.find("bake") != std::string::npos ||
                    action.find("sear") != std::string::npos) ? 3200.0 : 1800.0;
        return {"sb_griddle_deck_01", "240V_Thermal_A", w};
    }

    // Subsystem 2: Sealed Pressure & Tallow Frying (2,800 W max on 240V Circuit A)
    if (tool.find("fry") != std::string::npos) {
        double w = (action.find("crisp") != std::string::npos ||
                    action.find("pressure") != std::string::npos) ? 2800.0 : 1900.0;
        return {"sb_fryer_suite_02", "240V_Thermal_A", w};
    }

    // Subsystem 3: Cryo-Chilling & Shear Emulsification (1,650 W max on 120V Circuit B)
    if (tool.find("blast_chiller") != std::string::npos || tool.find("chopper") != std::string::npos ||
        tool.find("blender") != std::string::npos || tool.find("sheeter") != std::string::npos) {
        double w = (tool.find("blast_chiller") != std::string::npos) ? 1450.0 : 1100.0;
        return {"sb_cryo_emulsifier_03", "120V_Aux_B", w};
    }

    // Subsystem 4: Scraped-Surface Freezing & Mix-In (1,400 W max on 120V Circuit B)
    if (tool.find("freezer") != std::string::npos || tool.find("auger") != std::string::npos ||
        tool.find("spindle") != std::string::npos) {
        double w = (tool.find("freezer") != std::string::npos) ? 1400.0 : 650.0;
        return {"sb_frozen_thermo_04", "120V_Aux_B", w};
    }

    // Subsystem 5: Gravimetric Espresso & Micro-Foam (1,950 W max on 240V Circuit A or split)
    if (tool.find("grinder") != std::string::npos || tool.find("tamper") != std::string::npos ||
        tool.find("grouphead") != std::string::npos || tool.find("steam_wand") != std::string::npos) {
        double w = (tool.find("grouphead") != std::string::npos ||
                    tool.find("steam_wand") != std::string::npos) ? 1850.0 : 450.0;
        return {"sb_mccafe_pid_05", "240V_Thermal_A", w};
    }

    // Subsystem 6: GrabABot Overhead Gantry & Tooling (850 W max on 120V Circuit B)
    return {"sb_grababot_gantry_06", "120V_Aux_B", 650.0};
}

} // namespace

PowerScheduler::PowerScheduler(PanelConfig config) : config_(config) {}

std::vector<ScheduledStep> PowerScheduler::schedule_batch(
    const CulinaryEngine& engine,
    const std::vector<BomOrderItem>& order) const {
    if (order.empty()) throw std::runtime_error("Schedule order list cannot be empty.");

    std::vector<ScheduledStep> scheduled;

    auto active_load_at = [&](double t, const std::string& bus_filter) -> double {
        double sum = 0.0;
        for (const auto& s : scheduled) {
            if (t >= s.start_sec && t < s.end_sec) {
                if (bus_filter.empty() || s.circuit_bus == bus_filter) {
                    sum += s.draw_watts;
                }
            }
        }
        return sum;
    };

    for (const auto& line : order) {
        if (line.quantity <= 0) throw std::runtime_error("Quantity must be >= 1 for " + line.item_id);
        const MenuItem* found = nullptr;
        for (const auto& item : engine.catalog()) {
            if (item.id == line.item_id) {
                found = &item;
                break;
            }
        }
        if (!found) throw std::runtime_error("Unknown menu item id: " + line.item_id);

        for (int b = 1; b <= line.quantity; ++b) {
            double earliest_start = 0.0;

            for (size_t i = 0; i < found->steps.size(); ++i) {
                const auto& st = found->steps[i];
                auto p = map_tool_power(st.tool, st.action);
                const double bus_limit = (p.circuit_bus == "240V_Thermal_A")
                    ? config_.circuit_a_240v_watts
                    : config_.circuit_b_120v_watts;
                if (p.watts > config_.max_total_watts || p.watts > bus_limit) {
                    throw std::runtime_error(
                        "Panel budget too low: " + found->id + " step " + st.tool + "." + st.action +
                        " needs " + std::to_string(static_cast<int>(p.watts)) + " W on " + p.circuit_bus);
                }

                double candidate_t = earliest_start;
                bool delayed = false;

                while (true) {
                    // Load only rises where a scheduled step starts, so checking the window's
                    // opening and every start inside it covers the whole window.
                    std::vector<double> probes{candidate_t};
                    for (const auto& s : scheduled) {
                        if (s.start_sec > candidate_t && s.start_sec < candidate_t + st.duration_sec) {
                            probes.push_back(s.start_sec);
                        }
                    }
                    double resume_t = -1.0;
                    for (double probe : probes) {
                        if (active_load_at(probe, "") + p.watts <= config_.max_total_watts &&
                            active_load_at(probe, p.circuit_bus) + p.watts <= bus_limit) continue;
                        // Nothing frees up before the first step active here ends.
                        double first_end = std::numeric_limits<double>::infinity();
                        for (const auto& s : scheduled) {
                            if (probe >= s.start_sec && probe < s.end_sec) first_end = std::min(first_end, s.end_sec);
                        }
                        resume_t = std::max(resume_t, first_end);
                    }
                    if (resume_t < 0.0) break;
                    delayed = true;
                    candidate_t = resume_t;
                }

                ScheduledStep entry{
                    found->id,
                    b,
                    static_cast<int>(i + 1),
                    st.tool,
                    st.action,
                    p.subsystem_id,
                    p.circuit_bus,
                    candidate_t,
                    candidate_t + st.duration_sec,
                    p.watts,
                    delayed
                };
                scheduled.push_back(entry);
                earliest_start = entry.end_sec;
            }
        }
    }

    std::sort(scheduled.begin(), scheduled.end(), [](const ScheduledStep& a, const ScheduledStep& b) {
        if (std::abs(a.start_sec - b.start_sec) > 0.01) return a.start_sec < b.start_sec;
        return a.item_id < b.item_id;
    });

    return scheduled;
}

std::string PowerScheduler::format_schedule_report(
    const CulinaryEngine& engine,
    const std::vector<BomOrderItem>& order,
    bool as_json) const {
    auto steps = schedule_batch(engine, order);

    double total_makespan = 0.0;
    double peak_total_w = 0.0;
    double peak_bus_a_w = 0.0;
    double peak_bus_b_w = 0.0;
    double total_kwh = 0.0;
    int shed_events = 0;

    for (const auto& s : steps) {
        total_makespan = std::max(total_makespan, s.end_sec);
        total_kwh += (s.draw_watts / 1000.0) * ((s.end_sec - s.start_sec) / 3600.0);
        if (s.load_shed_delayed) shed_events++;
    }

    for (double t = 0.0; t < total_makespan; t += 1.0) {
        double tot = 0.0, bus_a = 0.0, bus_b = 0.0;
        for (const auto& s : steps) {
            if (t >= s.start_sec && t < s.end_sec) {
                tot += s.draw_watts;
                if (s.circuit_bus == "240V_Thermal_A") bus_a += s.draw_watts;
                else bus_b += s.draw_watts;
            }
        }
        peak_total_w = std::max(peak_total_w, tot);
        peak_bus_a_w = std::max(peak_bus_a_w, bus_a);
        peak_bus_b_w = std::max(peak_bus_b_w, bus_b);
    }

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);

    if (as_json) {
        oss << "{\n  \"panel_limits\": {\n"
            << "    \"max_total_watts\": " << config_.max_total_watts << ",\n"
            << "    \"circuit_a_240v_watts\": " << config_.circuit_a_240v_watts << ",\n"
            << "    \"circuit_b_120v_watts\": " << config_.circuit_b_120v_watts << "\n"
            << "  },\n  \"telemetry_summary\": {\n"
            << "    \"makespan_sec\": " << total_makespan << ",\n"
            << "    \"peak_total_watts\": " << peak_total_w << ",\n"
            << "    \"peak_240v_thermal_a_watts\": " << peak_bus_a_w << ",\n"
            << "    \"peak_120v_aux_b_watts\": " << peak_bus_b_w << ",\n"
            << "    \"total_energy_kwh\": " << total_kwh << ",\n"
            << "    \"load_shed_deferrals\": " << shed_events << "\n"
            << "  },\n  \"timeline\": [\n";
        for (size_t i = 0; i < steps.size(); ++i) {
            const auto& s = steps[i];
            oss << "    {\"start_sec\": " << s.start_sec
                << ", \"end_sec\": " << s.end_sec
                << ", \"item_id\": \"" << s.item_id << "\""
                << ", \"batch\": " << s.batch_index
                << ", \"seq\": " << s.step_seq
                << ", \"subsystem\": \"" << s.subsystem_id << "\""
                << ", \"bus\": \"" << s.circuit_bus << "\""
                << ", \"tool\": \"" << s.tool << "\""
                << ", \"action\": \"" << s.action << "\""
                << ", \"watts\": " << s.draw_watts
                << ", \"load_shed_delayed\": " << (s.load_shed_delayed ? "true" : "false") << "}";
            if (i + 1 < steps.size()) oss << ",";
            oss << "\n";
        }
        oss << "  ]\n}";
        return oss.str();
    }

    oss << "=== BigDickDonalds & SophiesBakeries Electrical Load-Shedding Schedule ===\n"
        << "Panel Budget: " << config_.max_total_watts << " W Total ("
        << config_.circuit_a_240v_watts << " W on 240V_Thermal_A | "
        << config_.circuit_b_120v_watts << " W on 120V_Aux_B)\n"
        << "Peak Draw:    " << peak_total_w << " W Total ("
        << peak_bus_a_w << " W Bus A | " << peak_bus_b_w << " W Bus B) -> BREAKER SAFE\n"
        << "Makespan:     " << total_makespan << " s (" << (total_makespan / 60.0) << " min) | "
        << "Energy: " << total_kwh << " kWh | Load-Shed Deferrals: " << shed_events << "\n\n";

    for (const auto& s : steps) {
        oss << "  [" << std::setw(6) << s.start_sec << "s -> " << std::setw(6) << s.end_sec << "s] "
            << std::left << std::setw(26) << (s.item_id + "#" + std::to_string(s.batch_index))
            << std::setw(22) << (s.tool + "." + s.action)
            << std::right << std::setw(7) << s.draw_watts << " W (" << s.circuit_bus << ")"
            << (s.load_shed_delayed ? " [LOAD-SHED]" : "") << "\n";
    }
    return oss.str();
}

} // namespace bdd
