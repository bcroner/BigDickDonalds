#include "bdd/culinary_engine.hpp"
#include "bdd/power_scheduler.hpp"
#include "bdd/sophies_standard.hpp"
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    bdd::CulinaryEngine engine;
    bdd::SophiesBakeriesStandard standard;
    bdd::PowerScheduler scheduler;

    assert(engine.catalog().size() == 13);
    assert(standard.equipment_list().size() == 6);

    const std::vector<bdd::BomOrderItem> family_batch = {
        {"double_quarter_smash", 4},
        {"tallow_shoestring_fries", 4},
        {"overrun_vanilla_mcflurry", 4},
        {"butter_croissant_8pack", 1},
        {"mccafe_caramel_macchiato", 4}
    };

    auto timeline = scheduler.schedule_batch(engine, family_batch);
    assert(!timeline.empty());

    // Verify no timestamp exceeds residential panel budget
    for (const auto& step : timeline) {
        double active_total = 0.0;
        for (const auto& other : timeline) {
            if (step.start_sec >= other.start_sec && step.start_sec < other.end_sec) {
                active_total += other.draw_watts;
            }
        }
        assert(active_total <= 7200.01);
    }

    auto report = scheduler.format_schedule_report(engine, family_batch, false);
    assert(report.find("BREAKER SAFE") != std::string::npos);

    std::cout << "All 13 recipes, SophiesBakeries standard, and residential breaker scheduler tests passed.\n";
    return 0;
}
