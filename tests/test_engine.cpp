#include "bdd/culinary_engine.hpp"
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    bdd::CulinaryEngine engine;
    assert(engine.catalog().size() == 9);

    assert(!engine.by_category(bdd::Category::BreakfastGriddle).empty());
    assert(!engine.by_category(bdd::Category::ChickenAndEmulsions).empty());
    assert(!engine.by_category(bdd::Category::FrozenThermodynamics).empty());
    assert(!engine.by_category(bdd::Category::McCafeCalibration).empty());

    const std::vector<std::string> items = {
        "double_quarter_smash",
        "sausage_egg_mcmuffin",
        "maple_mcgriddle_stack",
        "tempura_chicken_nuggets",
        "buttermilk_crispy_mcchicken",
        "overrun_vanilla_mcflurry",
        "mccafe_caramel_macchiato"
    };

    const std::vector<bdd::TransportProtocol> protos = {
        bdd::TransportProtocol::ROS2,
        bdd::TransportProtocol::GRPC,
        bdd::TransportProtocol::WebSockets,
        bdd::TransportProtocol::UDP_KernelBridge,
        bdd::TransportProtocol::SerialCAN
    };

    for (const auto& id : items) {
        for (auto proto : protos) {
            auto plan = engine.export_grababot_plan(id, proto);
            assert(plan.find("bcroner/GrabABot") != std::string::npos);
        }
    }

    std::cout << "All 9 recipes x 5 transport protocols verified.\n";
    return 0;
}
