#include "bdd/culinary_engine.hpp"
#include "bdd/power_scheduler.hpp"
#include "bdd/sophies_standard.hpp"
#include <iostream>
#include <string>
#include <vector>

static bdd::BomOrderItem parse_bom_token(const std::string& token) {
    auto colon = token.find(':');
    if (colon == std::string::npos) return {token, 1};
    return {token.substr(0, colon), std::stoi(token.substr(colon + 1))};
}

int main(int argc, char** argv) {
    bdd::CulinaryEngine engine;
    bdd::SophiesBakeriesStandard standard;

    if (argc < 2 || std::string(argv[1]) == "--menu") {
        std::cout << "=== BigDickDonalds v0.8.0 Full Home Automation Menu ===\n";
        for (const auto& item : engine.catalog()) {
            std::cout << " [" << bdd::CulinaryEngine::category_name(item.category) << "] "
                      << item.id << " (" << item.name
                      << ") | Home Cost: $" << item.estimated_cost_usd << "\n";
        }
        return 0;
    }

    if (std::string(argv[1]) == "--standard") {
        bool as_json = (argc >= 3 && std::string(argv[2]) == "--json");
        std::cout << standard.export_manifest(as_json) << "\n";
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

    if (std::string(argv[1]) == "--bom" && argc >= 3) {
        try {
            std::vector<bdd::BomOrderItem> order;
            bool as_json = false;
            for (int i = 2; i < argc; ++i) {
                std::string arg = argv[i];
                if (arg == "--json") as_json = true;
                else order.push_back(parse_bom_token(arg));
            }
            std::cout << engine.generate_bom_report(order, as_json) << "\n";
            return 0;
        } catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << "\n";
            return 1;
        }
    }

    if (std::string(argv[1]) == "--schedule" && argc >= 3) {
        try {
            std::vector<bdd::BomOrderItem> order;
            bdd::PanelConfig panel{};
            bool as_json = false;
            for (int i = 2; i < argc; ++i) {
                std::string arg = argv[i];
                if (arg == "--json") {
                    as_json = true;
                } else if (arg == "--max-watts" && i + 1 < argc) {
                    panel.max_total_watts = std::stod(argv[++i]);
                } else {
                    order.push_back(parse_bom_token(arg));
                }
            }
            bdd::PowerScheduler scheduler(panel);
            std::cout << scheduler.format_schedule_report(engine, order, as_json) << "\n";
            return 0;
        } catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << "\n";
            return 1;
        }
    }

    std::cerr << "Usage:\n"
              << "  bdd_cli --menu\n"
              << "  bdd_cli --standard [--json]\n"
              << "  bdd_cli --plan <item_id> [--protocol ros2|grpc|websockets|udp|serial_can]\n"
              << "  bdd_cli --bom <item_id[:qty]> [<item_id[:qty]> ...] [--json]\n"
              << "  bdd_cli --schedule <item_id[:qty]> [...] [--max-watts W] [--json]\n";
    return 1;
}
