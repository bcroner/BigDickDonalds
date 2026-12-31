#include "bdd/sophies_standard.hpp"
#include <iomanip>
#include <sstream>

namespace bdd {

SophiesBakeriesStandard::SophiesBakeriesStandard() {
    equipment_ = {
        {
            "sb_griddle_deck_01",
            "Multi-Zone Griddle & Steam Deck",
            "Dual-Zone PID Chrome Griddle + Countertop Steam-Injection Deck Oven",
            "Up to 8 people (24x18 in)",
            "COTS_Prosumer",
            1450.00,
            3200.0,
            "CAN / Modbus-TCP",
            {
                "232C Maillard smash-burger searing (140 N press)",
                "148C steam-ring poached eggs & maple-crystal griddle cakes",
                "Steam-injected sourdough English muffins, brioche buns & viennoiserie"
            }
        },
        {
            "sb_fryer_suite_02",
            "Sealed Pressure & Tallow Frying",
            "6L Filtered Tallow Dual-Vat Fryer + Miniaturized 4L Tabletop Pressure Fryer",
            "Up to 8 people (1.5 kg/batch)",
            "Scaled_Prosumer_Target",
            1680.00,
            2800.0,
            "CAN / PID-SSR",
            {
                "Triple-cooked beef-tallow shoestring fries (165C par / 191C finish)",
                "Vacuum-tumbled tempura chicken nuggets (185C)",
                "Sealed 175C pressure-fried buttermilk chicken fillets"
            }
        },
        {
            "sb_cryo_emulsifier_03",
            "Cryo-Chilling & Shear Emulsification",
            "3L Glycol-Jacketed Cutter-Mixer + 4-Pan Countertop Blast Chiller",
            "Up to 8 people (3.0 L bowl)",
            "Scaled_Prosumer_Target",
            1890.00,
            1650.0,
            "CAN / PWM-BLDC",
            {
                "Sub-2C chicken skin collagen & meat paste emulsification (3,200 RPM)",
                "8,500 RPM lacto-fermented umami special sauce emulsion",
                "-18C flash-dry fry freezing & cold pastry butter lamination"
            }
        },
        {
            "sb_frozen_thermo_04",
            "Scraped-Surface Freezing & Mix-In",
            "2.5L Scraped-Surface Overrun Freezer + 420 RPM Planetary Spindle Mixer",
            "Up to 8 people (8x 220g servings)",
            "Scaled_Prosumer_Target",
            1520.00,
            1400.0,
            "CAN / Stepper-Auger",
            {
                "-6.5C scraped-surface custard soft-serve with 45% air overrun",
                "420 RPM planetary cookie/candy fold-in (McFlurry & artisan gelato)"
            }
        },
        {
            "sb_mccafe_pid_05",
            "Gravimetric Espresso & Micro-Foam",
            "64mm Flat-Burr Gravimetric Grinder + 147 N Auto-Tamper + Dual-Boiler 9-Bar PID",
            "Up to 8 people (back-to-back shots)",
            "COTS_Prosumer",
            1790.00,
            1950.0,
            "USB-Serial / CAN",
            {
                "260-micron gravimetric dosing (18.5g) & 147 N level tamping",
                "93.2C @ 9.0-bar double-ristretto extraction & 63C auto-steamed micro-foam"
            }
        },
        {
            "sb_grababot_gantry_06",
            "GrabABot Overhead Gantry & Tooling",
            "2.2m XYZ Linear Gantry + 6-DOF Manipulator + Magnetic Quick-Change Tool Rack",
            "Up to 8 people (full autonomous line)",
            "Scaled_Prosumer_Target",
            2400.00,
            850.0,
            "UDP :5570 / ROS2 / gRPC / CAN",
            {
                "Autonomous transport across Griddle, Fryer, Cryo, Frozen & Espresso zones",
                "Quick-swap tools: spatula_press, fry_basket, sauce_gun, die_former, soft_gripper"
            }
        }
    };
}

const std::vector<EquipmentSpec>& SophiesBakeriesStandard::equipment_list() const noexcept {
    return equipment_;
}

std::string SophiesBakeriesStandard::export_manifest(bool as_json) const {
    double total_cost = 0.0;
    double peak_watts = 0.0;
    for (const auto& eq : equipment_) {
        total_cost += eq.est_hardware_cost_usd;
        peak_watts += eq.power_watts;
    }

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);

    if (as_json) {
        oss << "{\n  \"standard\": \"bcroner/SophiesBakeries Entry-Level Home Standard\",\n"
            << "  \"household_capacity\": 8,\n"
            << "  \"total_est_capex_usd\": " << total_cost << ",\n"
            << "  \"installed_connected_watts\": " << peak_watts << ",\n"
            << "  \"subsystems\": [\n";
        for (size_t i = 0; i < equipment_.size(); ++i) {
            const auto& eq = equipment_[i];
            oss << "    {\"id\": \"" << eq.id << "\""
                << ", \"subsystem\": \"" << eq.subsystem << "\""
                << ", \"name\": \"" << eq.name << "\""
                << ", \"scale_rating\": \"" << eq.scale_rating << "\""
                << ", \"maturity_status\": \"" << eq.maturity_status << "\""
                << ", \"est_hardware_cost_usd\": " << eq.est_hardware_cost_usd
                << ", \"power_watts\": " << eq.power_watts
                << ", \"control_interface\": \"" << eq.control_interface << "\"}";
            if (i + 1 < equipment_.size()) oss << ",";
            oss << "\n";
        }
        oss << "  ]\n}";
        return oss.str();
    }

    oss << "=== bcroner/SophiesBakeries Entry-Level Standard (Up to 8 People) ===\n"
        << "Total Estimated Hardware CapEx: $" << total_cost
        << " | Connected Nameplate Load: " << peak_watts << " W\n\n";
    for (const auto& eq : equipment_) {
        oss << "[" << eq.id << "] " << eq.subsystem << " (" << eq.maturity_status << ")\n"
            << "  Hardware:  " << eq.name << "\n"
            << "  Capacity:  " << eq.scale_rating << " | Cost: $" << eq.est_hardware_cost_usd
            << " | Power: " << eq.power_watts << " W | Bus: " << eq.control_interface << "\n"
            << "  Capabilities:\n";
        for (const auto& cap : eq.unlocked_capabilities) {
            oss << "    * " << cap << "\n";
        }
        oss << "\n";
    }
    return oss.str();
}

} // namespace bdd
