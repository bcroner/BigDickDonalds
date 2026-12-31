#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace bdd {

enum class Category {
    BurgersAndFries,
    BreakfastGriddle,
    ChickenAndEmulsions,
    FrozenThermodynamics,
    McCafeCalibration,
    SophiesArtisanBakery
};

enum class TransportProtocol {
    ROS2,
    GRPC,
    WebSockets,
    UDP_KernelBridge,
    SerialCAN
};

struct MacroProfile {
    double kcal_per_100g{0.0};
    double protein_g_per_100g{0.0};
    double carbs_g_per_100g{0.0};
    double fat_g_per_100g{0.0};
    double sodium_mg_per_100g{0.0};
};

struct Ingredient {
    std::string name;
    double grams;
    double target_temp_c;
    double cost_per_kg_usd{0.0};
    MacroProfile macros{};
};

struct ActuatorStep {
    std::string tool;
    std::string action;
    double duration_sec;
    double target_temp_c;
    double force_newtons;
    double rpm_or_bar{0.0};
};

struct MenuItem {
    std::string id;
    Category category;
    std::string name;
    double estimated_cost_usd;
    std::vector<Ingredient> ingredients;
    std::vector<ActuatorStep> steps;
};

struct BomOrderItem {
    std::string item_id;
    int quantity{1};
};

class CulinaryEngine {
public:
    CulinaryEngine();
    [[nodiscard]] const std::vector<MenuItem>& catalog() const noexcept;
    [[nodiscard]] std::vector<MenuItem> by_category(Category cat) const;
    [[nodiscard]] std::string export_grababot_plan(
        const std::string& item_id,
        TransportProtocol proto = TransportProtocol::UDP_KernelBridge) const;
    [[nodiscard]] std::string generate_bom_report(
        const std::vector<BomOrderItem>& order,
        bool as_json = false) const;

    static std::string category_name(Category cat);
    static std::string protocol_name(TransportProtocol proto);
    static TransportProtocol parse_protocol(const std::string& name);

private:
    std::vector<MenuItem> catalog_;
};

} // namespace bdd
