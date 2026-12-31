#include "bdd/bdb_exporter.hpp"
#include "bdd/culinary_engine.hpp"
#include "bdd/power_scheduler.hpp"
#include "bdd/sophies_standard.hpp"
#include <iomanip>
#include <iostream>
#include <stdexcept>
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

    const std::string command = (argc < 2) ? "--menu" : argv[1];

    if (command == "--menu") {
        try {
            bdd::MenuFilter filter;
            bool as_json = false, as_markdown = false;
            for (int i = 2; i < argc; ++i) {
                const std::string arg = argv[i];
                if (arg == "--json") as_json = true;
                else if (arg == "--markdown") as_markdown = true;
                else if (arg == "--chain" && i + 1 < argc) filter.chain = argv[++i];
                else if (arg == "--category" && i + 1 < argc) filter.category = argv[++i];
                else if (arg == "--search" && i + 1 < argc) filter.search = argv[++i];
                else throw std::runtime_error("Unexpected --menu argument: " + arg);
            }
            if (as_markdown) {
                std::cout << engine.export_menu_markdown();
                return 0;
            }
            if (as_json) {
                std::cout << engine.export_menu_json(filter) << "\n";
                return 0;
            }
            const auto items = engine.filter(filter);
            std::cout << "=== BigDickDonalds v1.5.0 Full Home Automation Menu ===\n"
                      << std::fixed << std::setprecision(2);
            for (const auto* item : items) {
                std::cout << " [" << bdd::CulinaryEngine::category_name(item->category) << "] "
                          << item->id << " (" << item->name
                          << ") | Home Cost: $" << item->estimated_cost_usd
                          << " | " << engine.find_chain(item->chain).name << "\n";
            }
            return 0;
        } catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << "\n";
            return 1;
        }
    }

    if (command == "--chains") {
        if (argc >= 3 && std::string(argv[2]) == "--json") {
            std::cout << engine.export_chains_json() << "\n";
            return 0;
        }
        for (const auto& c : engine.chains()) {
            std::cout << std::left << std::setw(22) << c.key << c.name << " ("
                      << engine.filter({c.key, "", ""}).size() << " items)\n";
        }
        return 0;
    }

    if (command == "--info" && argc >= 3) {
        try {
            const bool as_json = (argc >= 4 && std::string(argv[3]) == "--json");
            std::cout << engine.export_item_info(argv[2], as_json) << "\n";
            return 0;
        } catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << "\n";
            return 1;
        }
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

    if (std::string(argv[1]) == "--export-bdb" && argc >= 4) {
        try {
            std::string out_path = argv[2];
            std::vector<bdd::BomOrderItem> order;
            bdd::PanelConfig panel{};
            bdd::TransportProtocol proto = bdd::TransportProtocol::UDP_KernelBridge;

            for (int i = 3; i < argc; ++i) {
                std::string arg = argv[i];
                if (arg == "--max-watts" && i + 1 < argc) {
                    panel.max_total_watts = std::stod(argv[++i]);
                } else if (arg == "--protocol" && i + 1 < argc) {
                    proto = bdd::CulinaryEngine::parse_protocol(argv[++i]);
                } else {
                    order.push_back(parse_bom_token(arg));
                }
            }

            bdd::PowerScheduler scheduler(panel);
            bdd::BdbExporter::export_batch_archive(out_path, engine, standard, scheduler, order, proto);
            std::cout << bdd::BdbExporter::inspect_archive(out_path) << "\n";
            return 0;
        } catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << "\n";
            return 1;
        }
    }

    if (std::string(argv[1]) == "--inspect-bdb" && argc >= 3) {
        try {
            std::cout << bdd::BdbExporter::inspect_archive(argv[2]) << "\n";
            return 0;
        } catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << "\n";
            return 1;
        }
    }

    std::cerr << "Usage:\n"
              << "  bdd_cli --menu [--chain NAME] [--category C] [--search WORDS] [--json | --markdown]\n"
              << "  bdd_cli --chains [--json]\n"
              << "  bdd_cli --info <item_id> [--json]\n"
              << "  bdd_cli --standard [--json]\n"
              << "  bdd_cli --plan <item_id> [--protocol ros2|grpc|websockets|udp|serial_can]\n"
              << "  bdd_cli --bom <item_id[:qty]> [<item_id[:qty]> ...] [--json]\n"
              << "  bdd_cli --schedule <item_id[:qty]> [...] [--max-watts W] [--json]\n"
              << "  bdd_cli --export-bdb <file.bdb> <item_id[:qty]> [...] [--max-watts W] [--protocol P]\n"
              << "  bdd_cli --inspect-bdb <file.bdb>\n";
    return 1;
}
