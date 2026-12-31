#include "bdd/culinary_engine.hpp"
#include <cassert>
#include <iostream>

int main() {
    bdd::CulinaryEngine engine;
    assert(engine.catalog().size() >= 3);
    auto plan = engine.export_grababot_plan("tallow_shoestring_fries");
    assert(plan.find("bcroner/GrabABot") != std::string::npos);
    std::cout << "All BigDickDonalds engine tests passed.\n";
    return 0;
}
