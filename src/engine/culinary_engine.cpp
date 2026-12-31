#include "bdd/culinary_engine.hpp"
#include <sstream>
#include <stdexcept>

namespace bdd {

CulinaryEngine::CulinaryEngine() {
    catalog_ = {
        {
            "double_quarter_smash",
            "Double Half-Pound Dry-Aged Smash Stack",
            2.45,
            {
                {"80/20 Chuck-Brisket Grind", 226.8, 4.0},
                {"Potato Brioche Bun", 65.0, 22.0},
                {"Aged Sharp Cheddar", 42.0, 6.0},
                {"Kosher Salt & Black Pepper", 3.5, 20.0},
                {"Dill Pickle Chips & Diced White Onion", 30.0, 4.0}
            },
            {
                {"griddle_zone_1", "preheat", 120.0, 232.0, 0.0},
                {"spatula_press", "smash_patty", 8.0, 232.0, 140.0},
                {"spatula_blade", "sear_crust", 55.0, 232.0, 0.0},
                {"spatula_blade", "flip_and_cheese", 35.0, 232.0, 5.0},
                {"gripper_arm", "assemble_stack", 12.0, 65.0, 3.0}
            }
        },
        {
            "tallow_shoestring_fries",
            "Triple-Cooked Beef Tallow Shoestring Fries",
            0.68,
            {
                {"Russet Burbank Potatoes (6mm julienne)", 170.0, 4.0},
                {"Rendered Beef Tallow", 500.0, 190.0},
                {"Dextrose & Sea Salt Brine", 8.0, 75.0}
            },
            {
                {"fry_basket_1", "blanch_brine", 240.0, 77.0, 0.0},
                {"blast_chiller", "flash_dry_freeze", 600.0, -18.0, 0.0},
                {"fry_basket_1", "par_fry", 120.0, 165.0, 0.0},
                {"fry_basket_1", "crisp_finish", 90.0, 191.0, 0.0},
                {"seasoning_tumbler", "salt_toss", 6.0, 85.0, 8.0}
            }
        },
        {
            "secret_emulsion_sauce",
            "Lacto-Fermented Umami Special Sauce",
            0.32,
            {
                {"Egg Yolk & Avocado Oil Emulsion", 120.0, 4.0},
                {"Finely Minced Dill Relish", 35.0, 4.0},
                {"White Wine Vinegar & Mustard", 18.0, 4.0},
                {"Smoked Paprika, Garlic & Onion Powder", 6.0, 20.0}
            },
            {
                {"immersion_blender", "emulsify", 25.0, 6.0, 15.0},
                {"sauce_gun", "dose_portion", 2.0, 6.0, 12.0}
            }
        }
    };
}

const std::vector<MenuItem>& CulinaryEngine::catalog() const noexcept {
    return catalog_;
}

std::string CulinaryEngine::export_grababot_plan(const std::string& item_id) const {
    for (const auto& item : catalog_) {
        if (item.id == item_id) {
            std::ostringstream oss;
            oss << "{\n  \"target_robot\": \"bcroner/GrabABot\",\n";
            oss << "  \"recipe_id\": \"" << item.id << "\",\n";
            oss << "  \"est_cost_usd\": " << item.estimated_cost_usd << ",\n";
            oss << "  \"trajectory_steps\": [\n";
            for (size_t i = 0; i < item.steps.size(); ++i) {
                const auto& s = item.steps[i];
                oss << "    {\"tool\": \"" << s.tool
                    << "\", \"action\": \"" << s.action
                    << "\", \"duration_sec\": " << s.duration_sec
                    << ", \"temp_c\": " << s.target_temp_c
                    << ", \"force_n\": " << s.force_newtons << "}";
                if (i + 1 < item.steps.size()) oss << ",";
                oss << "\n";
            }
            oss << "  ]\n}";
            return oss.str();
        }
    }
    throw std::runtime_error("Unknown menu item id: " + item_id);
}

} // namespace bdd
