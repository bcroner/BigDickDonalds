#pragma once

#include "bdd/culinary_engine.hpp"
#include <string>
#include <vector>

namespace bdd {

struct PanelConfig {
    double max_total_watts{7200.0};   // e.g., 240V/30A (5,760W cont.) + 120V/20A (1,920W cont.)
    double circuit_a_240v_watts{5760.0}; // Heavy thermal: Griddle/Deck Oven + Fryer Suite
    double circuit_b_120v_watts{1920.0}; // Cryo/Emulsifier + Frozen + Espresso + GrabABot Gantry
};

struct ScheduledStep {
    std::string item_id;
    int batch_index{1};
    int step_seq{1};
    std::string tool;
    std::string action;
    std::string subsystem_id;
    std::string circuit_bus;
    double start_sec{0.0};
    double end_sec{0.0};
    double draw_watts{0.0};
    bool load_shed_delayed{false};
};

class PowerScheduler {
public:
    explicit PowerScheduler(PanelConfig config = PanelConfig{});

    [[nodiscard]] std::vector<ScheduledStep> schedule_batch(
        const CulinaryEngine& engine,
        const std::vector<BomOrderItem>& order) const;

    [[nodiscard]] std::string format_schedule_report(
        const CulinaryEngine& engine,
        const std::vector<BomOrderItem>& order,
        bool as_json = false) const;

private:
    PanelConfig config_;
};

} // namespace bdd
