#include "bdd/culinary_engine.hpp"
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    bdd::CulinaryEngine engine;

    if (argc < 2 || std::string(argv[1]) == "--menu") {
        std::cout << "=== BigDickDonalds v0.2.0 Full Home Automation Menu ===\n";
        for (const auto& item : engine.catalog()) {
            std::cout << " [" << bdd::CulinaryEngine::category_name(item.category) << "] "
                      << item.id << " (" << item.name
                      << ") | Home Cost: $" << item.estimated_cost_usd << "\n";
        }
        return 0;
    }

    if (std::string(argv[1]) == "--plan" && argc >= 3) {
        try {
            bdd::TransportProtocol proto = bdd::TransportProtocol::UDP_KernelBridge;
            if (argc >= 5 && std::string(argv[3]) == "--protocol") {
                proto = bdd::CulinaryEngine::parse_protocol(argv[4]);
            }
            std::cout << engine.export_grababot_plan(argv[2], proto) << "\n";
            return 0;
        } catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << "\n";
            return 1;
        }
    }

    std::cerr << "Usage: bdd_cli [--menu | --plan <item_id> [--protocol ros2|grpc|websockets|udp|serial_can]]\n";
    return 1;
}
