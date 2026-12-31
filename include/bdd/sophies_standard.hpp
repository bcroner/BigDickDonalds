#pragma once

#include <string>
#include <vector>

namespace bdd {

struct EquipmentSpec {
    std::string id;
    std::string subsystem;
    std::string name;
    std::string scale_rating;
    std::string maturity_status; // "COTS_Prosumer" or "Scaled_Prosumer_Target"
    double est_hardware_cost_usd;
    double power_watts;
    std::string control_interface;
    std::vector<std::string> unlocked_capabilities;
};

class SophiesBakeriesStandard {
public:
    SophiesBakeriesStandard();
    [[nodiscard]] const std::vector<EquipmentSpec>& equipment_list() const noexcept;
    [[nodiscard]] std::string export_manifest(bool as_json = false) const;

private:
    std::vector<EquipmentSpec> equipment_;
};

} // namespace bdd
