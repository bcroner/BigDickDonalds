#include "bdd/culinary_engine.hpp"
#include "../menu/menu_data.hpp"
#include "bdd/json_util.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <map>
#include <sstream>
#include <stdexcept>

namespace bdd {

namespace {

std::string normalize(const std::string& text) {
    std::string out;
    for (unsigned char c : text) {
        if (std::isalnum(c)) out += static_cast<char>(std::tolower(c));
    }
    return out;
}

std::string lower(std::string text) {
    for (char& c : text) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return text;
}

std::string json_list(const std::vector<std::string>& values) {
    std::string out = "[";
    for (size_t i = 0; i < values.size(); ++i) {
        if (i > 0) out += ", ";
        out += json_quote(values[i]);
    }
    return out + "]";
}

std::string join(const std::vector<std::string>& values) {
    std::string out;
    for (const auto& v : values) out += (out.empty() ? "" : ", ") + v;
    return out;
}

// The original thirteen recipes predate the chain menus, so their chain, serving and
// food-safety details live here. cook_step is the action the core probe follows.
void annotate_house_recipes(std::vector<MenuItem>& catalog) {
    struct Note {
        const char* id;
        const char* chain;
        const char* copycat_of;
        int servings;
        double min_core_temp_c;
        const char* cook_step;
        std::vector<std::string> allergens;
    };
    const std::vector<Note> notes = {
        {"double_quarter_smash", "mcdonalds", "Double Quarter Pounder with Cheese", 1, 71.1, "flip_and_cheese", {"egg", "milk", "wheat"}},
        {"tallow_shoestring_fries", "mcdonalds", "World Famous Fries (original tallow era)", 1, 0.0, "", {}},
        {"secret_emulsion_sauce", "mcdonalds", "Big Mac Sauce", 6, 0.0, "", {"egg"}},
        {"sausage_egg_mcmuffin", "mcdonalds", "Sausage McMuffin with Egg", 1, 71.1, "sear_sausage", {"egg", "milk", "wheat"}},
        {"maple_mcgriddle_stack", "mcdonalds", "Bacon, Egg & Cheese McGriddles", 1, 71.1, "fold_scrambled_egg", {"egg", "milk", "wheat"}},
        {"tempura_chicken_nuggets", "mcdonalds", "Chicken McNuggets (10 pc)", 1, 73.9, "par_set_and_crisp_fry", {"peanut"}},
        {"buttermilk_crispy_mcchicken", "mcdonalds", "McChicken", 1, 73.9, "fry_fillet_sealed", {"egg", "milk", "soy", "wheat"}},
        {"overrun_vanilla_mcflurry", "mcdonalds", "McFlurry with Oreo Cookies", 1, 0.0, "", {"egg", "milk", "soy", "wheat"}},
        {"mccafe_caramel_macchiato", "mcdonalds", "McCafe Caramel Macchiato", 1, 0.0, "", {"milk"}},
        {"butter_croissant_8pack", "sophies_bakeries", "", 8, 0.0, "", {"milk", "wheat"}},
        {"country_sourdough_boule", "sophies_bakeries", "", 8, 0.0, "", {"wheat"}},
        {"potato_brioche_buns_8pack", "sophies_bakeries", "", 8, 0.0, "", {"egg", "milk", "wheat"}},
        {"brown_butter_cinnamon_rolls_8pack", "sophies_bakeries", "", 8, 0.0, "", {"egg", "milk", "wheat"}},
    };
    for (const auto& note : notes) {
        const auto item = std::find_if(catalog.begin(), catalog.end(),
                                       [&](const MenuItem& m) { return m.id == note.id; });
        if (item == catalog.end()) throw std::runtime_error(std::string("Missing house recipe: ") + note.id);
        item->chain = note.chain;
        item->copycat_of = note.copycat_of;
        item->servings = note.servings;
        item->min_core_temp_c = note.min_core_temp_c;
        item->allergens = note.allergens;
        if (note.min_core_temp_c > 0.0) {
            const auto cooked = std::find_if(item->steps.begin(), item->steps.end(),
                                             [&](const ActuatorStep& s) { return s.action == note.cook_step; });
            if (cooked == item->steps.end()) throw std::runtime_error(std::string("Missing cook step in ") + note.id);
            item->steps.insert(cooked + 1, CulinaryEngine::core_probe_step(note.min_core_temp_c));
        }
    }
}

} // namespace

CulinaryEngine::CulinaryEngine() {
    catalog_ = {
        {
            "double_quarter_smash",
            Category::BurgersAndFries,
            "Double Half-Pound Dry-Aged Smash Stack",
            2.45,
            {
                {"80/20 Chuck-Brisket Grind", 226.8, 4.0, 8.20, {254.0, 17.2, 0.0, 20.0, 66.0}},
                {"Potato Brioche Bun", 65.0, 22.0, 4.50, {285.0, 8.5, 49.0, 5.2, 460.0}},
                {"Aged Sharp Cheddar", 42.0, 6.0, 9.80, {403.0, 22.9, 3.1, 33.3, 653.0}},
                {"Kosher Salt & Black Pepper", 3.5, 20.0, 3.00, {0.0, 0.0, 0.0, 0.0, 38758.0}},
                {"Dill Pickle Chips & Diced White Onion", 30.0, 4.0, 3.60, {24.0, 0.7, 5.1, 0.2, 620.0}}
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
                {"Russet Burbank Potatoes (6mm julienne)", 170.0, 4.0, 1.80, {79.0, 2.1, 18.1, 0.1, 6.0}},
                {"Rendered Beef Tallow (absorbed portion)", 24.0, 190.0, 11.50, {902.0, 0.0, 0.0, 100.0, 0.0}},
                {"Dextrose & Sea Salt Brine", 8.0, 75.0, 3.20, {180.0, 0.0, 45.0, 0.0, 19300.0}}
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
                {"Egg Yolk & Avocado Oil Emulsion", 120.0, 4.0, 6.80, {680.0, 1.4, 0.6, 75.0, 310.0}},
                {"Finely Minced Dill Relish", 35.0, 4.0, 3.90, {78.0, 0.5, 18.0, 0.3, 810.0}},
                {"White Wine Vinegar & Mustard", 18.0, 4.0, 4.20, {42.0, 2.1, 3.8, 1.9, 690.0}},
                {"Smoked Paprika, Garlic & Onion Powder", 6.0, 20.0, 14.00, {310.0, 13.0, 62.0, 7.5, 68.0}}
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
                {"Sourdough English Muffin (split)", 57.0, 22.0, 3.80, {235.0, 8.2, 46.0, 1.8, 415.0}},
                {"Pasture-Raised Grade AA Egg", 55.0, 4.0, 5.40, {143.0, 12.6, 0.7, 9.5, 142.0}},
                {"Heritage Pork Sage Sausage Patty", 68.0, 4.0, 7.90, {325.0, 16.5, 1.2, 28.0, 740.0}},
                {"Cultured Butter & Sharp American-Style Cheddar", 28.0, 6.0, 9.20, {440.0, 17.5, 2.5, 39.0, 820.0}}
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
                {"Buttermilk Pancake Batter", 95.0, 12.0, 3.10, {227.0, 6.4, 38.0, 5.1, 439.0}},
                {"Dehydrated Grade-A Maple Crystals", 14.0, 20.0, 24.00, {380.0, 0.0, 95.0, 0.0, 12.0}},
                {"Thick-Cut Applewood Bacon & Folded Egg", 85.0, 4.0, 9.60, {295.0, 19.2, 1.1, 23.5, 680.0}}
            },
            {
                {"batter_dispenser", "deposit_cakes_with_crystals", 8.0, 178.0, 2.0, 0.0},
                {"griddle_zone_2", "bake_cakes", 95.0, 178.0, 0.0, 0.0},
                {"spatula_blade", "flip_cakes", 50.0, 178.0, 2.5, 0.0},
                {"griddle_zone_2", "render_bacon", 360.0, 180.0, 8.0, 0.0},
                {"griddle_zone_2", "fold_scrambled_egg", 120.0, 150.0, 2.0, 0.0},
                {"gripper_arm", "assemble_mcgriddle", 10.0, 70.0, 3.0, 0.0}
            }
        },
        {
            "tempura_chicken_nuggets",
            Category::ChickenAndEmulsions,
            "10-Piece Vacuum-Tumbled Tempura Chicken Nuggets",
            1.42,
            {
                {"Skinless Chicken Breast & Rib Meat", 160.0, 2.0, 6.40, {120.0, 22.5, 0.0, 2.6, 65.0}},
                {"Chicken Skin Collagen Emulsion & Phosphate Brine", 25.0, 2.0, 3.20, {195.0, 11.0, 1.5, 16.0, 980.0}},
                {"Cornstarch, Rice Flour & Baking Powder Tempura Batter", 45.0, 8.0, 2.90, {355.0, 4.2, 81.0, 0.8, 520.0}},
                {"High-Oleic Peanut/Tallow Fry Absorption", 18.0, 185.0, 7.50, {884.0, 0.0, 0.0, 100.0, 0.0}}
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
                {"Boneless Chicken Thigh Fillet", 145.0, 4.0, 5.90, {144.0, 19.6, 0.0, 7.0, 82.0}},
                {"Buttermilk & Pickle-Brine Marinade", 40.0, 4.0, 2.40, {48.0, 3.3, 4.9, 1.5, 640.0}},
                {"Seasoned Wheat-Potato Dredge & Fry Oil", 38.0, 20.0, 3.50, {420.0, 7.8, 64.0, 14.5, 790.0}},
                {"Toasted Potato Bun, Shredded Iceberg & Kewpie-Style Mayo", 85.0, 8.0, 5.10, {275.0, 6.2, 34.0, 12.4, 430.0}}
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
                {"14%-Butterfat Vanilla Custard Base", 180.0, 3.0, 3.60, {198.0, 4.1, 21.0, 11.2, 78.0}},
                {"Stabilizer & Dextrose Freezing-Point Depressant", 6.0, 3.0, 6.50, {365.0, 0.0, 91.0, 0.0, 15.0}},
                {"Crushed Dark Cocoa Sandwich Cookies", 32.0, 20.0, 6.90, {472.0, 4.8, 70.0, 19.5, 385.0}}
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
                {"Medium-Dark Arabica Espresso Beans (18.5g dose)", 18.5, 21.0, 18.00, {9.0, 0.5, 1.5, 0.2, 5.0}},
                {"Whole Micro-Foamed Milk", 240.0, 4.0, 1.45, {61.0, 3.2, 4.8, 3.3, 43.0}},
                {"Burnt-Sugar Vanilla & Salted Caramel Reduction", 22.0, 22.0, 8.90, {315.0, 0.4, 74.0, 2.1, 290.0}}
            },
            {
                {"conical_burr_grinder", "grind_260_micron", 6.5, 24.0, 15.0, 450.0},
                {"auto_tamper", "tamp_level", 2.0, 24.0, 147.0, 0.0},
                {"pid_grouphead", "extract_36g_yield", 27.0, 93.2, 0.0, 9.0},
                {"steam_wand", "stretch_and_texture_milk", 22.0, 63.0, 0.0, 1.4},
                {"gripper_arm", "layer_espresso_and_caramel", 8.0, 65.0, 2.0, 0.0}
            }
        },
        {
            "butter_croissant_8pack",
            Category::SophiesArtisanBakery,
            "Sophie's 27-Layer 84%-Butterfat Laminated Croissants (8-Pack)",
            3.65,
            {
                {"T55 French Pastry & Bread Flour Blend", 420.0, 18.0, 2.40, {364.0, 11.2, 74.0, 1.2, 2.0}},
                {"84%-Butterfat Cultured Beurre Dry Tourage Slab", 240.0, 11.0, 11.50, {745.0, 0.8, 0.1, 84.0, 11.0}},
                {"Whole Milk, Osmotolerant Yeast, Sugar & Sea Salt", 265.0, 12.0, 2.10, {85.0, 3.4, 11.5, 2.8, 490.0}}
            },
            {
                {"blast_chiller", "temper_butter_and_detrempe", 180.0, 11.0, 0.0, 0.0},
                {"dough_sheeter_roller", "three_letter_folds_27_layers", 48.0, 12.5, 95.0, 60.0},
                {"gripper_arm", "cut_and_roll_8_crescents", 35.0, 14.0, 4.0, 0.0},
                {"steam_deck_oven", "proof_and_convection_bake", 1080.0, 196.0, 0.0, 0.0}
            }
        },
        {
            "country_sourdough_boule",
            Category::SophiesArtisanBakery,
            "Sophie's 78%-Hydration Tartine-Style Sourdough Boule (8 Servings)",
            1.85,
            {
                {"Organic Stone-Milled High-Protein Bread & Whole Wheat Flour", 500.0, 22.0, 2.60, {361.0, 12.8, 72.5, 1.5, 3.0}},
                {"Active Wild Levain Starter (20% inoculation)", 100.0, 25.0, 1.50, {180.0, 6.2, 36.0, 0.7, 2.0}},
                {"Filtered Water & Fine Sea Salt", 385.0, 26.0, 0.40, {0.0, 0.0, 0.0, 0.0, 1140.0}}
            },
            {
                {"bowl_chopper", "autolyse_and_rubaud_mix", 90.0, 25.5, 22.0, 140.0},
                {"gripper_arm", "coil_folds_and_shape_boule", 25.0, 25.0, 6.0, 0.0},
                {"blast_chiller", "cold_retard_fermentation", 600.0, 3.5, 0.0, 0.0},
                {"steam_deck_oven", "steam_inject_hearth_bake", 2280.0, 238.0, 0.0, 1.2}
            }
        },
        {
            "potato_brioche_buns_8pack",
            Category::SophiesArtisanBakery,
            "Sophie's Tangzhong Potato-Brioche Burger Buns (8-Pack)",
            2.20,
            {
                {"High-Protein Bread Flour & Yukon Gold Potato Mash", 440.0, 22.0, 2.30, {310.0, 10.4, 62.0, 1.1, 8.0}},
                {"Pasture-Raised Egg Yolks & Cultured Unsalted Butter", 145.0, 18.0, 8.40, {560.0, 7.8, 1.2, 58.0, 42.0}},
                {"Whole Milk, Honey, Instant Yeast & Sea Salt", 195.0, 26.0, 2.20, {112.0, 3.1, 18.5, 2.6, 540.0}}
            },
            {
                {"bowl_chopper", "develop_windowpane_gluten", 120.0, 24.5, 28.0, 180.0},
                {"die_former", "divide_and_round_8_buns", 14.0, 24.0, 18.0, 0.0},
                {"steam_deck_oven", "steam_proof_and_golden_bake", 960.0, 192.0, 0.0, 0.0}
            }
        },
        {
            "brown_butter_cinnamon_rolls_8pack",
            Category::SophiesArtisanBakery,
            "Sophie's Brown-Butter Brioche Cinnamon Rolls & Cream Cheese Glaze (8-Pack)",
            3.40,
            {
                {"Enriched Brioche Dough (Flour, Milk, Eggs, Butter)", 520.0, 22.0, 3.90, {345.0, 8.6, 48.0, 13.2, 360.0}},
                {"Noisette Brown Butter, Dark Muscovado & Ceylon Cinnamon", 165.0, 24.0, 8.80, {540.0, 0.9, 44.0, 41.0, 28.0}},
                {"Whipped Cream Cheese, Vanilla Bean & Powdered Sugar Glaze", 150.0, 18.0, 6.20, {385.0, 3.2, 56.0, 16.5, 195.0}}
            },
            {
                {"dough_sheeter_roller", "roll_rectangular_sheet", 20.0, 21.0, 45.0, 50.0},
                {"sauce_gun", "spread_brown_butter_cinnamon", 12.0, 26.0, 14.0, 0.0},
                {"gripper_arm", "spiral_roll_and_portion_8", 28.0, 22.0, 5.0, 0.0},
                {"steam_deck_oven", "bake_caramelized_spirals", 1320.0, 182.0, 0.0, 0.0}
            }
        }
    };

    annotate_house_recipes(catalog_);
    menu::append_chain_menus(chains_, catalog_);
    chains_.push_back({"sophies_bakeries", "Sophie's Bakeries", {"sophies", "sophiesbakery"}});
}

const std::vector<MenuItem>& CulinaryEngine::catalog() const noexcept {
    return catalog_;
}

std::vector<MenuItem> CulinaryEngine::by_category(Category cat) const {
    std::vector<MenuItem> filtered;
    for (const auto& item : catalog_) {
        if (item.category == cat) filtered.push_back(item);
    }
    return filtered;
}

const std::vector<ChainInfo>& CulinaryEngine::chains() const noexcept {
    return chains_;
}

const ChainInfo& CulinaryEngine::find_chain(const std::string& name_or_alias) const {
    const std::string wanted = normalize(name_or_alias);
    if (!wanted.empty()) {
        for (const auto& c : chains_) {
            if (normalize(c.key) == wanted || normalize(c.name) == wanted ||
                std::find(c.aliases.begin(), c.aliases.end(), wanted) != c.aliases.end()) {
                return c;
            }
        }
    }
    throw std::runtime_error("Unknown chain: " + name_or_alias + " (see --chains)");
}

const MenuItem& CulinaryEngine::find_item(const std::string& item_id) const {
    for (const auto& item : catalog_) {
        if (item.id == item_id) return item;
    }
    throw std::runtime_error("Unknown menu item id: " + item_id);
}

std::vector<const MenuItem*> CulinaryEngine::filter(const MenuFilter& f) const {
    const std::string chain_key = f.chain.empty() ? "" : find_chain(f.chain).key;
    std::vector<std::string> words;
    std::istringstream search(lower(f.search));
    for (std::string word; search >> word;) words.push_back(word);

    std::vector<const MenuItem*> out;
    bool category_exists = f.category.empty();
    for (const auto& item : catalog_) {
        const bool category_ok = f.category.empty() || category_name(item.category) == f.category;
        category_exists = category_exists || category_ok;
        if (!category_ok || (!chain_key.empty() && item.chain != chain_key)) continue;
        if (!words.empty()) {
            const std::string text = lower(item.id + " " + item.name + " " + item.copycat_of + " " +
                                           find_chain(item.chain).name);
            if (!std::all_of(words.begin(), words.end(),
                             [&](const std::string& w) { return text.find(w) != std::string::npos; })) continue;
        }
        out.push_back(&item);
    }
    if (!category_exists) throw std::runtime_error("Unknown category: " + f.category);
    return out;
}

NutritionTotals CulinaryEngine::nutrition(const MenuItem& item) {
    NutritionTotals t;
    for (const auto& ing : item.ingredients) {
        const double factor = ing.grams / 100.0;
        t.mass_g += ing.grams;
        t.cost_usd += ing.grams / 1000.0 * ing.cost_per_kg_usd;
        t.kcal += ing.macros.kcal_per_100g * factor;
        t.protein_g += ing.macros.protein_g_per_100g * factor;
        t.carbs_g += ing.macros.carbs_g_per_100g * factor;
        t.fat_g += ing.macros.fat_g_per_100g * factor;
        t.sodium_mg += ing.macros.sodium_mg_per_100g * factor;
    }
    return t;
}

ActuatorStep CulinaryEngine::core_probe_step(double min_core_temp_c) {
    return {"core_probe", "verify_core_temp", 6.0, min_core_temp_c, 1.0, 0.0};
}

std::string CulinaryEngine::export_chains_json() const {
    std::map<std::string, int> counts;
    for (const auto& item : catalog_) counts[item.chain]++;
    std::ostringstream oss;
    oss << "[\n";
    for (size_t i = 0; i < chains_.size(); ++i) {
        const auto& c = chains_[i];
        oss << "  {\"key\": " << json_quote(c.key) << ", \"name\": " << json_quote(c.name)
            << ", \"items\": " << counts[c.key] << "}" << (i + 1 < chains_.size() ? "," : "") << "\n";
    }
    oss << "]";
    return oss.str();
}

std::string CulinaryEngine::export_menu_json(const MenuFilter& f) const {
    const auto items = filter(f);
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << "[\n";
    for (size_t i = 0; i < items.size(); ++i) {
        const auto& item = *items[i];
        const auto n = nutrition(item);
        const double per = 1.0 / item.servings;
        oss << "  {\"id\": " << json_quote(item.id)
            << ", \"name\": " << json_quote(item.name)
            << ", \"chain\": " << json_quote(item.chain)
            << ", \"chain_name\": " << json_quote(find_chain(item.chain).name)
            << ", \"copycat_of\": " << json_quote(item.copycat_of)
            << ", \"category\": " << json_quote(category_name(item.category))
            << ", \"est_cost_usd\": " << item.estimated_cost_usd
            << ", \"servings\": " << item.servings
            << ", \"kcal_per_serving\": " << n.kcal * per
            << ", \"protein_g_per_serving\": " << n.protein_g * per
            << ", \"prep_ahead_hours\": " << item.prep_ahead_hours
            << ", \"min_core_temp_c\": " << item.min_core_temp_c
            << ", \"allergens\": " << json_list(item.allergens) << "}"
            << (i + 1 < items.size() ? "," : "") << "\n";
    }
    oss << "]";
    return oss.str();
}

std::string CulinaryEngine::export_menu_markdown() const {
    std::ostringstream oss;
    oss << std::fixed;
    oss << "<!-- Generated by: bdd_cli --menu --markdown > docs/MENU.md -->\n"
        << "# Full Copycat Menu\n\n"
        << catalog_.size() << " recipes across " << chains_.size() << " menus. "
        << "Cost and energy are estimates from the ingredient library; energy is per serving.\n";
    for (const auto& chain : chains_) {
        oss << "\n## " << chain.name << "\n\n"
            << "| Item ID | Recipe | Modelled on | Serves | Cost | kcal each |\n"
            << "| :--- | :--- | :--- | ---: | ---: | ---: |\n";
        for (const auto& item : catalog_) {
            if (item.chain != chain.key) continue;
            oss << "| `" << item.id << "` | " << item.name << " | "
                << (item.copycat_of.empty() ? "House recipe" : item.copycat_of) << " | " << item.servings
                << " | $" << std::setprecision(2) << item.estimated_cost_usd
                << " | " << std::setprecision(0) << std::floor(nutrition(item).kcal / item.servings + 0.5 + 1e-6) << " |\n";
        }
    }
    return oss.str();
}

std::string CulinaryEngine::export_item_info(const std::string& item_id, bool as_json) const {
    const auto& item = find_item(item_id);
    const auto n = nutrition(item);
    const double per = 1.0 / item.servings;
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);

    if (as_json) {
        oss << "{\n  \"id\": " << json_quote(item.id)
            << ",\n  \"name\": " << json_quote(item.name)
            << ",\n  \"chain\": " << json_quote(item.chain)
            << ",\n  \"copycat_of\": " << json_quote(item.copycat_of)
            << ",\n  \"category\": " << json_quote(category_name(item.category))
            << ",\n  \"est_cost_usd\": " << item.estimated_cost_usd
            << ",\n  \"servings\": " << item.servings
            << ",\n  \"prep_ahead_hours\": " << item.prep_ahead_hours
            << ",\n  \"min_core_temp_c\": " << item.min_core_temp_c
            << ",\n  \"allergens\": " << json_list(item.allergens)
            << ",\n  \"per_serving\": {\"kcal\": " << n.kcal * per << ", \"protein_g\": " << n.protein_g * per
            << ", \"carbs_g\": " << n.carbs_g * per << ", \"fat_g\": " << n.fat_g * per
            << ", \"sodium_mg\": " << n.sodium_mg * per << "}"
            << ",\n  \"ingredients\": [\n";
        for (size_t i = 0; i < item.ingredients.size(); ++i) {
            oss << "    {\"name\": " << json_quote(item.ingredients[i].name)
                << ", \"grams\": " << item.ingredients[i].grams << "}"
                << (i + 1 < item.ingredients.size() ? "," : "") << "\n";
        }
        oss << "  ],\n  \"steps\": [\n";
        for (size_t i = 0; i < item.steps.size(); ++i) {
            const auto& s = item.steps[i];
            oss << "    {\"seq\": " << (i + 1) << ", \"tool\": " << json_quote(s.tool)
                << ", \"action\": " << json_quote(s.action) << ", \"duration_sec\": " << s.duration_sec
                << ", \"temp_c\": " << s.target_temp_c << "}" << (i + 1 < item.steps.size() ? "," : "") << "\n";
        }
        oss << "  ]\n}";
        return oss.str();
    }

    oss << "=== " << item.name << " ===\n" << find_chain(item.chain).name;
    if (!item.copycat_of.empty()) oss << " | Modelled on: " << item.copycat_of;
    oss << "\nServes " << item.servings << " | Home cost $" << item.estimated_cost_usd << "\n"
        << "Per serving: " << n.kcal * per << " kcal | " << n.protein_g * per << "g P | "
        << n.carbs_g * per << "g C | " << n.fat_g * per << "g F | " << n.sodium_mg * per << " mg sodium\n"
        << "Allergens: " << (item.allergens.empty() ? "none of the US Big 9 in the listed ingredients" : join(item.allergens)) << "\n";
    if (item.prep_ahead_hours > 0.0) oss << "Start " << item.prep_ahead_hours << " h ahead (brine, proof or freeze)\n";
    if (item.min_core_temp_c > 0.0) {
        oss << "Cook to at least " << item.min_core_temp_c << " C / "
            << item.min_core_temp_c * 9.0 / 5.0 + 32.0 << " F at the core\n";
    }
    oss << "\nIngredients\n";
    for (const auto& ing : item.ingredients) oss << "  " << std::setw(8) << ing.grams << " g  " << ing.name << "\n";
    oss << "\nMethod\n";
    for (size_t i = 0; i < item.steps.size(); ++i) {
        const auto& s = item.steps[i];
        std::string action = s.action;
        std::replace(action.begin(), action.end(), '_', ' ');
        oss << "  " << (i + 1) << ". " << action << " (" << s.tool << ", " << s.duration_sec << " s, "
            << s.target_temp_c << " C)\n";
    }
    return oss.str();
}

std::string CulinaryEngine::category_name(Category cat) {
    switch (cat) {
        case Category::BurgersAndFries:      return "burgers_and_fries";
        case Category::BreakfastGriddle:     return "breakfast_griddle";
        case Category::ChickenAndEmulsions:  return "chicken_and_emulsions";
        case Category::FrozenThermodynamics: return "frozen_thermodynamics";
        case Category::McCafeCalibration:    return "mccafe_calibration";
        case Category::SophiesArtisanBakery: return "sophies_artisan_bakery";
        case Category::HotDogsAndSausages:   return "hot_dogs_and_sausages";
        case Category::TacosAndBurritos:     return "tacos_and_burritos";
        case Category::SubsAndSandwiches:    return "subs_and_sandwiches";
        case Category::PizzaAndPasta:        return "pizza_and_pasta";
        case Category::BowlsAndPlates:       return "bowls_and_plates";
        case Category::Seafood:              return "seafood";
        case Category::SidesAndSnacks:       return "sides_and_snacks";
        case Category::SaucesAndDips:        return "sauces_and_dips";
        case Category::Drinks:               return "drinks";
        case Category::SweetsAndBakery:      return "sweets_and_bakery";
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
            oss << "  \"chain\": " << json_quote(item.chain) << ",\n";
            oss << "  \"servings\": " << item.servings << ",\n";
            oss << "  \"prep_ahead_hours\": " << item.prep_ahead_hours << ",\n";
            oss << "  \"min_core_temp_c\": " << item.min_core_temp_c << ",\n";
            oss << "  \"allergens\": " << json_list(item.allergens) << ",\n";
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

std::string CulinaryEngine::generate_bom_report(
    const std::vector<BomOrderItem>& order,
    bool as_json) const {
    if (order.empty()) throw std::runtime_error("BOM order list cannot be empty.");

    struct AggregatedIng {
        double total_grams{0.0};
        double total_cost_usd{0.0};
    };

    std::map<std::string, AggregatedIng> grocery_list;
    double total_cost = 0.0;
    double total_kcal = 0.0;
    double total_protein = 0.0;
    double total_carbs = 0.0;
    double total_fat = 0.0;
    double total_sodium_mg = 0.0;
    double total_mass_g = 0.0;

    for (const auto& line : order) {
        if (line.quantity <= 0) throw std::runtime_error("Quantity must be >= 1 for " + line.item_id);
        const MenuItem* found = nullptr;
        for (const auto& item : catalog_) {
            if (item.id == line.item_id) {
                found = &item;
                break;
            }
        }
        if (!found) throw std::runtime_error("Unknown menu item id: " + line.item_id);

        for (const auto& ing : found->ingredients) {
            double scaled_g = ing.grams * static_cast<double>(line.quantity);
            double factor = scaled_g / 100.0;
            double ing_cost = (scaled_g / 1000.0) * ing.cost_per_kg_usd;

            grocery_list[ing.name].total_grams += scaled_g;
            grocery_list[ing.name].total_cost_usd += ing_cost;

            total_mass_g += scaled_g;
            total_cost += ing_cost;
            total_kcal += ing.macros.kcal_per_100g * factor;
            total_protein += ing.macros.protein_g_per_100g * factor;
            total_carbs += ing.macros.carbs_g_per_100g * factor;
            total_fat += ing.macros.fat_g_per_100g * factor;
            total_sodium_mg += ing.macros.sodium_mg_per_100g * factor;
        }
    }

    double kcal_per_dollar = (total_cost > 0.0) ? (total_kcal / total_cost) : 0.0;
    double cents_per_100kcal = (total_kcal > 0.0) ? ((total_cost * 100.0) / (total_kcal / 100.0)) : 0.0;
    double protein_per_dollar = (total_cost > 0.0) ? (total_protein / total_cost) : 0.0;

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);

    if (as_json) {
        oss << "{\n  \"batch_summary\": {\n"
            << "    \"total_mass_g\": " << total_mass_g << ",\n"
            << "    \"total_cost_usd\": " << total_cost << ",\n"
            << "    \"total_kcal\": " << total_kcal << ",\n"
            << "    \"protein_g\": " << total_protein << ",\n"
            << "    \"carbs_g\": " << total_carbs << ",\n"
            << "    \"fat_g\": " << total_fat << ",\n"
            << "    \"sodium_mg\": " << total_sodium_mg << ",\n"
            << "    \"kcal_per_dollar\": " << kcal_per_dollar << ",\n"
            << "    \"cents_per_100kcal\": " << cents_per_100kcal << ",\n"
            << "    \"protein_g_per_dollar\": " << protein_per_dollar << "\n"
            << "  },\n  \"grocery_bom\": [\n";
        size_t idx = 0;
        for (const auto& [name, agg] : grocery_list) {
            oss << "    {\"ingredient\": " << json_quote(name)
                << ", \"grams\": " << agg.total_grams
                << ", \"oz\": " << (agg.total_grams / 28.3495)
                << ", \"est_cost_usd\": " << agg.total_cost_usd << "}";
            if (++idx < grocery_list.size()) oss << ",";
            oss << "\n";
        }
        oss << "  ]\n}";
        return oss.str();
    }

    oss << "=== BigDickDonalds & SophiesBakeries Macro & Batch Grocery BOM ===\n";
    oss << "Order Line Items:\n";
    for (const auto& line : order) {
        oss << "  * " << line.quantity << "x " << line.item_id << "\n";
    }
    oss << "\n[Nutritional Macros & Energy Economics]\n"
        << "  Total Mass:       " << total_mass_g << " g (" << (total_mass_g / 453.592) << " lb)\n"
        << "  Total Energy:     " << total_kcal << " kcal\n"
        << "  Protein / Carbs / Fat: " << total_protein << "g P | "
        << total_carbs << "g C | " << total_fat << "g F\n"
        << "  Sodium:           " << total_sodium_mg << " mg\n"
        << "  Total Home Cost:  $" << total_cost << "\n"
        << "  Energy Yield:     " << kcal_per_dollar << " kcal / $1.00 ("
        << cents_per_100kcal << " cents per 100 kcal)\n"
        << "  Protein Yield:    " << protein_per_dollar << " g protein / $1.00\n\n";

    oss << "[Consolidated Grocery Bill of Materials (BOM)]\n";
    for (const auto& [name, agg] : grocery_list) {
        oss << "  - " << std::left << std::setw(58) << name
            << std::right << std::setw(8) << agg.total_grams << " g ("
            << std::setw(6) << (agg.total_grams / 28.3495) << " oz) | $"
            << agg.total_cost_usd << "\n";
    }
    return oss.str();
}

} // namespace bdd
