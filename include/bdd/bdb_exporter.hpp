#pragma once

#include "bdd/culinary_engine.hpp"
#include "bdd/power_scheduler.hpp"
#include "bdd/sophies_standard.hpp"
#include <cstdint>
#include <string>
#include <vector>

namespace bdd {

enum class BdbRecordType : uint16_t {
    BatchMetadata     = 0x0001,
    GrabABotPlan      = 0x0002,
    NutritionalBom    = 0x0003,
    PowerSchedule     = 0x0004,
    EquipmentStandard = 0x0005
};

#pragma pack(push, 1)
struct BdbFileHeader {
    char magic[8];          // "BDB\x01BDD\0"
    uint32_t version;       // 1
    uint32_t record_count;
    uint64_t created_epoch_sec;
    uint32_t payload_crc32;
    uint32_t reserved;
};

struct BdbRecordHeader {
    uint16_t record_type;
    uint16_t flags;         // 0 = raw UTF-8 JSON/telemetry frame
    uint32_t payload_bytes;
    uint32_t record_crc32;
};
#pragma pack(pop)

class BdbExporter {
public:
    static void export_batch_archive(
        const std::string& output_path,
        const CulinaryEngine& engine,
        const SophiesBakeriesStandard& standard,
        const PowerScheduler& scheduler,
        const std::vector<BomOrderItem>& order,
        TransportProtocol proto = TransportProtocol::UDP_KernelBridge);

    [[nodiscard]] static std::string inspect_archive(const std::string& bdb_path);
};

} // namespace bdd
