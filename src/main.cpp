#include "bdd/culinary_engine.hpp"
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    bdd::CulinaryEngine engine;

    if (argc < 2 || std::string(argv[1]) == "--menu") {
        std::cout << "=== BigDickDonalds Home Automation Menu ===\n";
        for (const auto& item : engine.catalog()) {
            std::cout << " - " << item.id << " (" << item.name
                      << ") | Home Cost: $" << item.estimated_cost_usd << "\n";
        }
        return 0;
    }

    if (std::string(argv[1]) == "--plan" && argc >= 3) {
        try {
            std::cout << engine.export_grababot_plan(argv[2]) << "\n";
            return 0;
        } catch (const std::exception& ex) {
            std::cerr << "Error: " << ex.what() << "\n";
            return 1;
        }
    }

    std::cerr << "Usage: bdd_cli [--menu | --plan <item_id>]\n";
    return 1;
}
