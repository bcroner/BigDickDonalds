#include "bdd/culinary_engine.hpp"
#include "bdd/sophies_standard.hpp"
#include <cassert>
#include <iostream>
#include <vector>

int main() {
    bdd::CulinaryEngine engine;
    bdd::SophiesBakeriesStandard standard;

    assert(engine.catalog().size() == 13);
    assert(engine.by_category(bdd::Category::SophiesArtisanBakery).size() == 4);
    assert(standard.equipment_list().size() == 6);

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

    auto bakery_bom = engine.generate_bom_report({
        {"butter_croissant_8pack", 1},
        {"country_sourdough_boule", 1},
        {"potato_brioche_buns_8pack", 1},
        {"brown_butter_cinnamon_rolls_8pack", 1}
    }, false);
    assert(bakery_bom.find("Consolidated Grocery Bill of Materials") != std::string::npos);

    std::cout << "All 13 recipes (including 4 SophiesBakeries artisan batches) x 5 transports verified.\n";
    return 0;
}
