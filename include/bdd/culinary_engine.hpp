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
    SophiesArtisanBakery,
    HotDogsAndSausages,
    TacosAndBurritos,
    SubsAndSandwiches,
    PizzaAndPasta,
    BowlsAndPlates,
    Seafood,
    SidesAndSnacks,
    SaucesAndDips,
    Drinks,
    SweetsAndBakery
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
    std::string chain{};                  // ChainInfo::key
    std::string copycat_of{};             // the menu item this is modelled on
    int servings{1};
    double prep_ahead_hours{0.0};         // brining, proofing, freezing before the line starts
    double min_core_temp_c{0.0};          // 0 when nothing raw needs a verified core temperature
    std::vector<std::string> allergens{}; // US "Big 9" allergens in the listed ingredients
};

struct ChainInfo {
    std::string key;
    std::string name;
    std::vector<std::string> aliases;     // normalized: lowercase letters and digits only
};

struct NutritionTotals {
    double mass_g{0.0};
    double cost_usd{0.0};
    double kcal{0.0};
    double protein_g{0.0};
    double carbs_g{0.0};
    double fat_g{0.0};
    double sodium_mg{0.0};
};

struct MenuFilter {
    std::string chain{};    // key, display name or alias; empty for all
    std::string category{}; // category_name(); empty for all
    std::string search{};   // case-insensitive; every word must match; empty for all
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
    [[nodiscard]] const std::vector<ChainInfo>& chains() const noexcept;
    // Both throw std::runtime_error when nothing matches the name given.
    [[nodiscard]] const ChainInfo& find_chain(const std::string& name_or_alias) const;
    [[nodiscard]] const MenuItem& find_item(const std::string& item_id) const;
    [[nodiscard]] std::vector<const MenuItem*> filter(const MenuFilter& f) const;

    [[nodiscard]] std::string export_chains_json() const;
    [[nodiscard]] std::string export_menu_json(const MenuFilter& f = {}) const;
    [[nodiscard]] std::string export_menu_markdown() const;
    [[nodiscard]] std::string export_item_info(const std::string& item_id, bool as_json = false) const;
    [[nodiscard]] std::string export_grababot_plan(
        const std::string& item_id,
        TransportProtocol proto = TransportProtocol::UDP_KernelBridge) const;
    [[nodiscard]] std::string generate_bom_report(
        const std::vector<BomOrderItem>& order,
        bool as_json = false) const;

    static NutritionTotals nutrition(const MenuItem& item); // whole recipe, not per serving
    static ActuatorStep core_probe_step(double min_core_temp_c);
    static std::string category_name(Category cat);
    static std::string protocol_name(TransportProtocol proto);
    static TransportProtocol parse_protocol(const std::string& name);

private:
    std::vector<ChainInfo> chains_;
    std::vector<MenuItem> catalog_;
};

} // namespace bdd
