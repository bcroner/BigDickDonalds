#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace bdd {

struct Ingredient {
    std::string name;
    double grams;
    double target_temp_c;
};

struct ActuatorStep {
    std::string tool;        // e.g., "spatula_press", "fry_basket", "sauce_gun"
    std::string action;      // e.g., "sear", "flip", "submerge", "dispense"
    double duration_sec;
    double target_temp_c;
    double force_newtons;
};

struct MenuItem {
    std::string id;
    std::string name;
    double estimated_cost_usd;
    std::vector<Ingredient> ingredients;
    std::vector<ActuatorStep> steps;
};

class CulinaryEngine {
public:
    CulinaryEngine();
    [[nodiscard]] const std::vector<MenuItem>& catalog() const noexcept;
    [[nodiscard]] std::string export_grababot_plan(const std::string& item_id) const;

private:
    std::vector<MenuItem> catalog_;
};

} // namespace bdd
