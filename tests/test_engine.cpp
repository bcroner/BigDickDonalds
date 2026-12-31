#include "bdd/culinary_engine.hpp"
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    bdd::CulinaryEngine engine;
    assert(engine.catalog().size() == 9);

    const std::vector<bdd::TransportProtocol> protos = {
        bdd::TransportProtocol::ROS2,
        bdd::TransportProtocol::GRPC,
        bdd::TransportProtocol::WebSockets,
        bdd::TransportProtocol::UDP_KernelBridge,
        bdd::TransportProtocol::SerialCAN
    };

    for (const auto& item : engine.catalog()) {
        for (auto proto : protos) {
            auto plan = engine.export_grababot_plan(item.id, proto);
            assert(plan.find("bcroner/GrabABot") != std::string::npos);
        }
    }

    auto bom_text = engine.generate_bom_report({
        {"double_quarter_smash", 4},
        {"tallow_shoestring_fries", 4},
        {"secret_emulsion_sauce", 2}
    }, false);
    assert(bom_text.find("kcal / $1.00") != std::string::npos);
    assert(bom_text.find("Consolidated Grocery Bill of Materials") != std::string::npos);

    auto bom_json = engine.generate_bom_report({{"mccafe_caramel_macchiato", 2}}, true);
    assert(bom_json.find("\"kcal_per_dollar\"") != std::string::npos);

    std::cout << "All 9 recipes x 5 transports + Macro/Cost-per-Calorie/Batch BOM tests passed.\n";
    return 0;
}
