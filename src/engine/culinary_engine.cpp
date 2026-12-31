#include "bdd/culinary_engine.hpp"
#include <sstream>
#include <stdexcept>
#include <algorithm>

namespace bdd {

CulinaryEngine::CulinaryEngine() {
    catalog_ = {
        {
            "double_quarter_smash",
            Category::BurgersAndFries,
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
                {"griddle_zone_1", "preheat", 120.0, 232.0, 0.0, 0.0},
                {"spatula_press", "smash_patty", 8.0, 232.0, 140.0, 0.0},
                {"spatula_blade", "sear_crust", 55.0, 232.0, 0.0, 0.0},
                {"spatula_blade", "flip_and_cheese", 35.0, 232.0, 5.0, 0.0},
                {"gripper_arm", "assemble_stack", 12.0, 65.0, 3.0, 0.0}
            }
        },
        {
            "tallow_shoestring_fries",
            Category::BurgersAndFries,
            "Triple-Cooked Beef Tallow Shoestring Fries",
            0.68,
            {
                {"Russet Burbank Potatoes (6mm julienne)", 170.0, 4.0},
                {"Rendered Beef Tallow", 500.0, 190.0},
                {"Dextrose & Sea Salt Brine", 8.0, 75.0}
            },
            {
                {"fry_basket_1", "blanch_brine", 240.0, 77.0, 0.0, 0.0},
                {"blast_chiller", "flash_dry_freeze", 600.0, -18.0, 0.0, 0.0},
                {"fry_basket_1", "par_fry", 120.0, 165.0, 0.0, 0.0},
                {"fry_basket_1", "crisp_finish", 90.0, 191.0, 0.0, 0.0},
                {"seasoning_tumbler", "salt_toss", 6.0, 85.0, 8.0, 35.0}
            }
        },
        {
            "secret_emulsion_sauce",
            Category::BurgersAndFries,
            "Lacto-Fermented Umami Special Sauce",
            0.32,
            {
                {"Egg Yolk & Avocado Oil Emulsion", 120.0, 4.0},
                {"Finely Minced Dill Relish", 35.0, 4.0},
                {"White Wine Vinegar & Mustard", 18.0, 4.0},
                {"Smoked Paprika, Garlic & Onion Powder", 6.0, 20.0}
            },
            {
                {"immersion_blender", "emulsify", 25.0, 6.0, 15.0, 8500.0},
                {"sauce_gun", "dose_portion", 2.0, 6.0, 12.0, 0.0}
            }
        },
        {
            "sausage_egg_mcmuffin",
            Category::BreakfastGriddle,
            "Heritage Sage Sausage & Steam-Ring Egg Muffin",
            1.15,
            {
                {"Sourdough English Muffin (split)", 57.0, 22.0},
                {"Pasture-Raised Grade AA Egg", 55.0, 4.0},
                {"Heritage Pork Sage Sausage Patty", 68.0, 4.0},
                {"Cultured Butter & Sharp American-Style Cheddar", 28.0, 6.0}
            },
            {
                {"toaster_platen", "toast_and_butter", 45.0, 205.0, 4.0, 0.0},
                {"egg_ring_zone", "steam_poach_egg", 150.0, 148.0, 1.5, 0.0},
                {"griddle_zone_2", "sear_sausage", 110.0, 190.0, 12.0, 0.0},
                {"gripper_arm", "stack_breakfast", 10.0, 68.0, 3.0, 0.0}
            }
        },
        {
            "maple_mcgriddle_stack",
            Category::BreakfastGriddle,
            "Crystallized Maple-Infused Buttermilk Griddle Stack",
            1.38,
            {
                {"Buttermilk Pancake Batter", 95.0, 12.0},
                {"Dehydrated Grade-A Maple Crystals", 14.0, 20.0},
                {"Thick-Cut Applewood Bacon & Folded Egg", 85.0, 4.0}
            },
            {
                {"batter_dispenser", "deposit_cakes_with_crystals", 8.0, 178.0, 2.0, 0.0},
                {"griddle_zone_2", "bake_cakes", 95.0, 178.0, 0.0, 0.0},
                {"spatula_blade", "flip_cakes", 50.0, 178.0, 2.5, 0.0},
                {"gripper_arm", "assemble_mcgriddle", 10.0, 70.0, 3.0, 0.0}
            }
        },
        {
            "tempura_chicken_nuggets",
            Category::ChickenAndEmulsions,
            "10-Piece Vacuum-Tumbled Tempura Chicken Nuggets",
            1.42,
            {
                {"Skinless Chicken Breast & Rib Meat", 160.0, 2.0},
                {"Chicken Skin Collagen Emulsion & Phosphate Brine", 25.0, 2.0},
                {"Cornstarch, Rice Flour & Baking Powder Tempura Batter", 45.0, 8.0},
                {"High-Oleic Peanut/Tallow Blend", 500.0, 185.0}
            },
            {
                {"bowl_chopper", "emulsify_meat_paste", 40.0, 1.5, 45.0, 3200.0},
                {"die_former", "stamp_boot_bell_ball_bone", 6.0, 2.0, 80.0, 0.0},
                {"batter_curtain", "coat_predust_and_tempura", 8.0, 8.0, 1.0, 0.0},
                {"fry_basket_2", "par_set_and_crisp_fry", 210.0, 185.0, 0.0, 0.0}
            }
        },
        {
            "buttermilk_crispy_mcchicken",
            Category::ChickenAndEmulsions,
            "Brined Thigh-Fillet Crispy Chicken Sandwich",
            1.65,
            {
                {"Boneless Chicken Thigh Fillet", 145.0, 4.0},
                {"Buttermilk & Pickle-Brine Marinade", 40.0, 4.0},
                {"Seasoned Wheat-Potato Dredge", 38.0, 20.0},
                {"Toasted Potato Bun, Shredded Iceberg & Kewpie-Style Mayo", 85.0, 8.0}
            },
            {
                {"pressure_fryer", "fry_fillet_sealed", 260.0, 175.0, 0.0, 0.0},
                {"sauce_gun", "dispense_mayo", 2.0, 6.0, 10.0, 0.0},
                {"gripper_arm", "assemble_chicken_sandwich", 9.0, 72.0, 3.0, 0.0}
            }
        },
        {
            "overrun_vanilla_mcflurry",
            Category::FrozenThermodynamics,
            "45%-Overrun Custard Soft-Serve & Crushed Cookie Flurry",
            0.92,
            {
                {"14%-Butterfat Vanilla Custard Base", 180.0, 3.0},
                {"Stabilizer & Dextrose Freezing-Point Depressant", 6.0, 3.0},
                {"Crushed Dark Cocoa Sandwich Cookies", 32.0, 20.0}
            },
            {
                {"scraped_surface_freezer", "churn_and_inject_air", 45.0, -6.5, 25.0, 180.0},
                {"auger_extruder", "dispense_swirl", 6.0, -6.2, 12.0, 60.0},
                {"spindle_mixer", "planetary_fold_mixins", 14.0, -5.8, 18.0, 420.0}
            }
        },
        {
            "mccafe_caramel_macchiato",
            Category::McCafeCalibration,
            "9-Bar PID Double-Ristretto Caramel Macchiato",
            0.78,
            {
                {"Medium-Dark Arabica Espresso Beans (18.5g dose)", 18.5, 21.0},
                {"Whole Micro-Foamed Milk", 240.0, 4.0},
                {"Burnt-Sugar Vanilla & Salted Caramel Reduction", 22.0, 22.0}
            },
            {
                {"conical_burr_grinder", "grind_260_micron", 6.5, 24.0, 15.0, 450.0},
                {"auto_tamper", "tamp_level", 2.0, 24.0, 147.0, 0.0},
                {"pid_grouphead", "extract_36g_yield", 27.0, 93.2, 0.0, 9.0},
                {"steam_wand", "stretch_and_texture_milk", 22.0, 63.0, 0.0, 1.4},
                {"gripper_arm", "layer_espresso_and_caramel", 8.0, 65.0, 2.0, 0.0}
            }
        }
    };
}

const std::vector<MenuItem>& CulinaryEngine::catalog() const noexcept {
    return catalog_;
}

std::vector<MenuItem> CulinaryEngine::by_category(Category cat) const {
    std::vector<MenuItem> filtered;
    for (const auto& item : catalog_) {
        if (item.category == cat) {
            filtered.push_back(item);
        }
    }
    return filtered;
}

std::string CulinaryEngine::category_name(Category cat) {
    switch (cat) {
        case Category::BurgersAndFries:      return "burgers_and_fries";
        case Category::BreakfastGriddle:     return "breakfast_griddle";
        case Category::ChickenAndEmulsions:  return "chicken_and_emulsions";
        case Category::FrozenThermodynamics: return "frozen_thermodynamics";
        case Category::McCafeCalibration:    return "mccafe_calibration";
    }
    return "unknown";
}

std::string CulinaryEngine::protocol_name(TransportProtocol proto) {
    switch (proto) {
        case TransportProtocol::ROS2:             return "ros2";
        case TransportProtocol::GRPC:             return "grpc";
        case TransportProtocol::WebSockets:       return "websockets";
        case TransportProtocol::UDP_KernelBridge: return "udp";
        case TransportProtocol::SerialCAN:        return "serial_can";
    }
    return "udp";
}

TransportProtocol CulinaryEngine::parse_protocol(const std::string& name) {
    if (name == "ros2") return TransportProtocol::ROS2;
    if (name == "grpc") return TransportProtocol::GRPC;
    if (name == "websockets" || name == "ws") return TransportProtocol::WebSockets;
    if (name == "udp") return TransportProtocol::UDP_KernelBridge;
    if (name == "serial_can" || name == "can") return TransportProtocol::SerialCAN;
    throw std::runtime_error("Unsupported transport protocol: " + name);
}

std::string CulinaryEngine::export_grababot_plan(
    const std::string& item_id,
    TransportProtocol proto) const {
    for (const auto& item : catalog_) {
        if (item.id == item_id) {
            std::ostringstream oss;
            oss << "{\n  \"target_robot\": \"bcroner/GrabABot\",\n";
            oss << "  \"transport\": \"" << protocol_name(proto) << "\",\n";
            oss << "  \"category\": \"" << category_name(item.category) << "\",\n";
            oss << "  \"recipe_id\": \"" << item.id << "\",\n";
            oss << "  \"est_cost_usd\": " << item.estimated_cost_usd << ",\n";
            oss << "  \"trajectory_steps\": [\n";
            for (size_t i = 0; i < item.steps.size(); ++i) {
                const auto& s = item.steps[i];
                oss << "    {\"seq\": " << (i + 1)
                    << ", \"tool\": \"" << s.tool
                    << "\", \"action\": \"" << s.action
                    << "\", \"duration_sec\": " << s.duration_sec
                    << ", \"temp_c\": " << s.target_temp_c
                    << ", \"force_n\": " << s.force_newtons
                    << ", \"rpm_or_bar\": " << s.rpm_or_bar << "}";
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
