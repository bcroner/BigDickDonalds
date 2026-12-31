#include "menu_data.hpp"
#include <algorithm>
#include <cmath>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace bdd::menu {
namespace {

struct IngredientRow {
    Ingredient base;       // grams left at 0
    std::string allergens; // one letter each, see ingredient_library.cpp
    double min_core_temp_c{0.0};
};

struct RoutineStep {
    ActuatorStep step;
    bool cook{false};
};

std::vector<std::string> split(std::string_view text, char sep) {
    std::vector<std::string> out;
    size_t start = 0;
    while (true) {
        const size_t end = text.find(sep, start);
        out.emplace_back(text.substr(start, end - start));
        if (end == std::string_view::npos) return out;
        start = end + 1;
    }
}

double number(const std::string& text, const std::string& where) {
    try {
        size_t used = 0;
        const double value = std::stod(text, &used);
        if (used == text.size() && std::isfinite(value)) return value;
    } catch (const std::exception&) {
    }
    throw std::runtime_error("Bad number '" + text + "' in " + where);
}

double core_temp_for(const std::string& raw_class, const std::string& where) {
    if (raw_class.empty()) return 0.0;
    switch (raw_class[0]) {
        case 'p': return 73.9;
        case 'g':
        case 'e': return 71.1;
        case 'w':
        case 'f': return 62.8;
        default: throw std::runtime_error("Unknown raw class in " + where);
    }
}

std::string allergen_name(char code) {
    switch (code) {
        case 'W': return "wheat";
        case 'M': return "milk";
        case 'E': return "egg";
        case 'S': return "soy";
        case 'P': return "peanut";
        case 'N': return "tree_nut";
        case 'F': return "fish";
        case 'C': return "shellfish";
        case 'Z': return "sesame";
        default: throw std::runtime_error(std::string("Unknown allergen code: ") + code);
    }
}

std::map<std::string, IngredientRow> load_ingredients() {
    std::map<std::string, IngredientRow> rows;
    for (const auto& line : split(ingredient_table(), '\n')) {
        if (line.empty()) continue;
        const auto f = split(line, '|');
        const std::string where = "ingredient row: " + line;
        if (f.size() != 10) throw std::runtime_error("Expected 10 fields in " + where);
        IngredientRow row;
        row.base.name = f[1];
        row.base.grams = 0.0;
        row.base.target_temp_c = number(f[2], where);
        row.base.cost_per_kg_usd = number(f[3], where);
        auto& m = row.base.macros;
        m.protein_g_per_100g = number(f[4], where);
        m.carbs_g_per_100g = number(f[5], where);
        m.fat_g_per_100g = number(f[6], where);
        m.sodium_mg_per_100g = number(f[7], where);
        m.kcal_per_100g = 4.0 * m.protein_g_per_100g + 4.0 * m.carbs_g_per_100g + 9.0 * m.fat_g_per_100g;
        for (const auto& code : split(f[8], ',')) {
            if (code.empty()) continue;
            if (code.size() != 1) throw std::runtime_error("Bad allergen list in " + where);
            (void)allergen_name(code[0]);
            row.allergens += code[0];
        }
        row.min_core_temp_c = core_temp_for(f[9], where);
        if (!rows.emplace(f[0], row).second) throw std::runtime_error("Duplicate " + where);
    }
    return rows;
}

std::map<std::string, std::vector<RoutineStep>> load_routines() {
    std::map<std::string, std::vector<RoutineStep>> routines;
    for (const auto& line : split(routine_table(), '\n')) {
        if (line.empty()) continue;
        const std::string where = "routine row: " + line;
        const auto name_and_steps = split(line, '|');
        if (name_and_steps.size() != 2) throw std::runtime_error("Bad " + where);
        std::vector<RoutineStep> steps;
        for (const auto& text : split(name_and_steps[1], ';')) {
            const auto f = split(text, ',');
            if (f.size() != 6 && !(f.size() == 7 && f[6] == "cook")) throw std::runtime_error("Bad " + where);
            steps.push_back({{f[0], f[1], number(f[2], where), number(f[3], where),
                              number(f[4], where), number(f[5], where)}, f.size() == 7});
        }
        if (!routines.emplace(name_and_steps[0], steps).second) throw std::runtime_error("Duplicate " + where);
    }
    return routines;
}

} // namespace

void append_chain_menus(std::vector<ChainInfo>& chains, std::vector<MenuItem>& catalog) {
    const auto pantry = load_ingredients();
    const auto routines = load_routines();
    std::set<std::string> seen_ids;
    for (const auto& item : catalog) seen_ids.insert(item.id);

    for (const auto& load : {burger_chains, hot_dog_and_mexican_chains, chicken_chains,
                             sandwich_and_pizza_chains, world_seafood_and_sweets_chains}) {
        for (const auto& chain : load()) {
            chains.push_back(chain.info);
            for (const auto& raw : chain.items) {
                const std::string where = std::string("menu item ") + raw.id;
                if (!seen_ids.insert(raw.id).second) throw std::runtime_error("Duplicate " + where);

                MenuItem item;
                item.id = raw.id;
                item.category = raw.category;
                item.name = raw.name;
                item.chain = chain.info.key;
                item.copycat_of = raw.copycat_of;
                item.servings = raw.servings;
                item.prep_ahead_hours = raw.prep_ahead_hours;

                std::set<char> allergen_codes;
                double cost = 0.0;
                for (const auto& token : split(raw.ingredients, ' ')) {
                    const auto kv = split(token, ':');
                    const auto it = pantry.find(kv[0]);
                    if (kv.size() != 2 || it == pantry.end()) {
                        throw std::runtime_error("Unknown ingredient '" + token + "' in " + where);
                    }
                    Ingredient ing = it->second.base;
                    ing.grams = number(kv[1], where);
                    if (ing.grams <= 0.0) throw std::runtime_error("Non-positive grams for '" + token + "' in " + where);
                    cost += ing.grams / 1000.0 * ing.cost_per_kg_usd;
                    item.min_core_temp_c = std::max(item.min_core_temp_c, it->second.min_core_temp_c);
                    allergen_codes.insert(it->second.allergens.begin(), it->second.allergens.end());
                    item.ingredients.push_back(ing);
                }
                // The nudge makes exact half-cents round up on every platform (ARM fuses
                // multiply-adds, which otherwise tips them the other way).
                item.estimated_cost_usd = std::floor(cost * 100.0 + 0.5 + 1e-6) / 100.0;
                for (char code : allergen_codes) item.allergens.push_back(allergen_name(code));

                size_t after_last_cook = 0;
                for (const auto& token : split(raw.routines, ' ')) {
                    const auto parts = split(token, '@');
                    const auto it = routines.find(parts[0]);
                    if (parts.size() > 2 || it == routines.end()) {
                        throw std::runtime_error("Unknown routine '" + token + "' in " + where);
                    }
                    auto steps = it->second;
                    if (parts.size() == 2) {
                        // Applies to every step that shares the longest duration, so both
                        // faces of a patty get the override.
                        double longest = 0.0;
                        for (const auto& s : steps) {
                            const bool preheat = s.step.action == "preheat";
                            if (!preheat) longest = std::max(longest, s.step.duration_sec);
                        }
                        for (auto& s : steps) {
                            if (s.step.duration_sec == longest) s.step.duration_sec = number(parts[1], where);
                        }
                    }
                    for (const auto& s : steps) {
                        item.steps.push_back(s.step);
                        if (s.cook) after_last_cook = item.steps.size();
                    }
                }
                if (item.min_core_temp_c > 0.0) {
                    if (after_last_cook == 0) throw std::runtime_error("Raw ingredient but no cook step in " + where);
                    item.steps.insert(item.steps.begin() + static_cast<std::ptrdiff_t>(after_last_cook),
                                      CulinaryEngine::core_probe_step(item.min_core_temp_c));
                }
                catalog.push_back(std::move(item));
            }
        }
    }
}

} // namespace bdd::menu
