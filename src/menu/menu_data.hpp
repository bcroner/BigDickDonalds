#pragma once
// Internal data tables behind CulinaryEngine. Menus are written in a compact
// text form and expanded (and validated) once at startup by menu_builder.cpp.

#include "bdd/culinary_engine.hpp"
#include <vector>

namespace bdd::menu {

struct RawItem {
    const char* id;          // globally unique, prefixed with the chain's short code
    Category category;
    const char* name;        // our name for it
    const char* copycat_of;  // the menu item it is modelled on
    const char* ingredients; // "key:grams key:grams ..." (keys from ingredient_library.cpp)
    const char* routines;    // "routine routine@seconds ..." (names from routine_library.cpp)
    int servings{1};
    double prep_ahead_hours{0.0}; // brining, proofing, freezing done before the line starts
};

struct RawChain {
    ChainInfo info;
    std::vector<RawItem> items;
};

std::vector<RawChain> burger_chains();
std::vector<RawChain> hot_dog_and_mexican_chains();
std::vector<RawChain> chicken_chains();
std::vector<RawChain> sandwich_and_pizza_chains();
std::vector<RawChain> world_seafood_and_sweets_chains();

// Text table: key|name|temp_c|usd_per_kg|protein|carbs|fat|sodium_mg|allergens|raw
const char* ingredient_table();
// Text table: routine|tool,action,sec,temp_c,newtons,rpm_or_bar[,cook];...
const char* routine_table();

// Expands every chain, throwing std::runtime_error naming the item on any bad data.
void append_chain_menus(std::vector<ChainInfo>& chains, std::vector<MenuItem>& catalog);

} // namespace bdd::menu
