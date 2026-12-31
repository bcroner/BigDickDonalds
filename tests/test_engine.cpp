#include "bdd/bdb_exporter.hpp"
#include "bdd/culinary_engine.hpp"
#include "bdd/power_scheduler.hpp"
#include "bdd/sophies_standard.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <set>
#include <stdexcept>
#include <vector>

// Unlike assert(), stays active in Release builds (the Docker image runs these tests).
#define CHECK(cond) \
    do { \
        if (!(cond)) { \
            std::cerr << "FAILED " << __FILE__ << ":" << __LINE__ << ": " #cond << "\n"; \
            return 1; \
        } \
    } while (false)

template <typename Fn>
static bool throws(Fn fn) {
    try {
        fn();
    } catch (const std::runtime_error&) {
        return true;
    }
    return false;
}

int main() {
    bdd::CulinaryEngine engine;
    bdd::SophiesBakeriesStandard standard;
    bdd::PowerScheduler scheduler;

    CHECK(engine.catalog().size() == 481);
    CHECK(engine.chains().size() == 98);
    CHECK(standard.equipment_list().size() == 6);

    // Every item is complete, belongs to a known chain, and is priced sensibly.
    std::set<std::string> ids;
    for (const auto& item : engine.catalog()) {
        const bool ok = [&] {
            if (!ids.insert(item.id).second) return false;
            if (item.name.empty() || item.ingredients.empty() || item.steps.empty() || item.servings < 1) return false;
            if (engine.find_chain(item.chain).key != item.chain) return false;
            if (item.copycat_of.empty() && item.chain != "sophies_bakeries") return false;
            const auto n = bdd::CulinaryEngine::nutrition(item);
            const double kcal = n.kcal / item.servings;
            const double cost = item.estimated_cost_usd / item.servings;
            if (kcal < 1.0 || kcal > 1500.0 || cost < 0.02 || cost > 8.0) return false;
            // Raw meat, fish or egg must be followed by a core-temperature check.
            const bool probed = std::any_of(item.steps.begin(), item.steps.end(), [&](const bdd::ActuatorStep& s) {
                return s.action == "verify_core_temp" && s.target_temp_c == item.min_core_temp_c;
            });
            if ((item.min_core_temp_c > 0.0) != probed) return false;
            return std::all_of(item.steps.begin(), item.steps.end(), [](const bdd::ActuatorStep& s) {
                return s.duration_sec > 0.0 && std::isfinite(s.target_temp_c);
            });
        }();
        if (!ok) std::cerr << "Bad catalog item: " << item.id << "\n";
        CHECK(ok);
        // Every item can be scheduled on the default residential panel.
        CHECK(!scheduler.schedule_batch(engine, {{item.id, 1}}).empty());
    }
    for (const auto& chain : engine.chains()) CHECK(!engine.filter({chain.key, "", ""}).empty());

    // Chicken is always taken to at least 73.9 C.
    CHECK(engine.find_item("kfc_original_8").min_core_temp_c == 73.9);
    CHECK(engine.find_item("tempura_chicken_nuggets").min_core_temp_c == 73.9);

    // Names, aliases and common misspellings all resolve.
    CHECK(engine.find_chain("Weinerschnitzels").key == "wienerschnitzel");
    CHECK(engine.find_chain("Carl's Jr.").key == "carls_jr");
    CHECK(engine.find_chain("Hardees").key == "carls_jr");
    CHECK(engine.find_chain("Wing Stop").key == "wingstop");
    CHECK(engine.find_chain("Jack In The Box").key == "jack_in_the_box");
    CHECK(engine.find_chain("BWW").key == "buffalo_wild_wings");
    CHECK(throws([&] { (void)engine.find_chain("nowhere burger"); }));
    CHECK(throws([&] { (void)engine.filter({"", "not_a_category", ""}); }));
    CHECK(engine.filter({"", "", "CRUNCHWRAP"}).size() == 1);

    // A panel too small for one appliance is an error, not an endless search.
    bdd::PanelConfig tiny;
    tiny.max_total_watts = 1000.0;
    CHECK(throws([&] { (void)bdd::PowerScheduler(tiny).schedule_batch(engine, {{"double_quarter_smash", 1}}); }));

    // Schedules never exceed the panel or either circuit.
    const bdd::PanelConfig panel;
    const auto steps = scheduler.schedule_batch(
        engine, {{"cj_double_western", 4}, {"wst_lemon_pepper", 2}, {"tb_crunch_hex", 3}, {"wen_frosty", 4}});
    for (const auto& at : steps) {
        double total = 0.0, bus_a = 0.0;
        for (const auto& s : steps) {
            if (at.start_sec < s.start_sec || at.start_sec >= s.end_sec) continue;
            total += s.draw_watts;
            if (s.circuit_bus == "240V_Thermal_A") bus_a += s.draw_watts;
        }
        CHECK(total <= panel.max_total_watts);
        CHECK(bus_a <= panel.circuit_a_240v_watts);
        CHECK(total - bus_a <= panel.circuit_b_120v_watts);
    }

    const std::vector<bdd::BomOrderItem> family_batch = {
        {"double_quarter_smash", 4},
        {"tallow_shoestring_fries", 4},
        {"butter_croissant_8pack", 1},
        {"mccafe_caramel_macchiato", 4},
        {"ws_chili_dog", 6}
    };

    const std::string test_bdb = "/tmp/bdd_test_batch.bdb";
    bdd::BdbExporter::export_batch_archive(test_bdb, engine, standard, scheduler, family_batch);
    auto summary = bdd::BdbExporter::inspect_archive(test_bdb);
    CHECK(summary.find("CRC32 VERIFIED") != std::string::npos);
    std::remove(test_bdb.c_str());

    std::cout << "All " << engine.catalog().size() << " recipes across " << engine.chains().size()
              << " menus, the SophiesBakeries standard, power scheduler, and .bdb CRC32 tests passed.\n";
    return 0;
}
