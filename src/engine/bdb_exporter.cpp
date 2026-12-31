#include "bdd/bdb_exporter.hpp"
#include <chrono>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace bdd {

namespace {
constexpr char kBdbMagic[8] = {'B', 'D', 'B', 0x01, 'B', 'D', 'D', '\0'};

uint32_t compute_crc32(const uint8_t* data, size_t len) {
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; ++i) {
        crc ^= data[i];
        for (int k = 0; k < 8; ++k) {
            crc = (crc >> 1) ^ (0xEDB88320u & (-(crc & 1u)));
        }
    }
    return ~crc;
}

std::string record_type_name(uint16_t type) {
    switch (static_cast<BdbRecordType>(type)) {
        case BdbRecordType::BatchMetadata:     return "BatchMetadata";
        case BdbRecordType::GrabABotPlan:      return "GrabABotPlan";
        case BdbRecordType::NutritionalBom:    return "NutritionalBom";
        case BdbRecordType::PowerSchedule:     return "PowerSchedule";
        case BdbRecordType::EquipmentStandard: return "EquipmentStandard";
    }
    return "UnknownRecord";
}

} // namespace

void BdbExporter::export_batch_archive(
    const std::string& output_path,
    const CulinaryEngine& engine,
    const SophiesBakeriesStandard& standard,
    const PowerScheduler& scheduler,
    const std::vector<BomOrderItem>& order,
    TransportProtocol proto) {
    if (order.empty()) throw std::runtime_error("Cannot export .bdb archive for an empty order.");

    struct PendingRecord {
        BdbRecordType type;
        std::string payload;
    };

    std::vector<PendingRecord> records;

    // 1. BatchMetadata record
    {
        std::ostringstream meta;
        meta << "{\n  \"source_repo\": \"bcroner/BigDickDonalds\",\n"
             << "  \"target_db\": \"bcroner/BriansDB\",\n"
             << "  \"robot_fleet\": \"bcroner/GrabABot\",\n"
             << "  \"bakery_standard\": \"bcroner/SophiesBakeries\",\n"
             << "  \"order\": [\n";
        for (size_t i = 0; i < order.size(); ++i) {
            meta << "    {\"item_id\": \"" << order[i].item_id
                 << "\", \"quantity\": " << order[i].quantity << "}";
            if (i + 1 < order.size()) meta << ",";
            meta << "\n";
        }
        meta << "  ]\n}";
        records.push_back({BdbRecordType::BatchMetadata, meta.str()});
    }

    // 2. GrabABotPlan records for each unique ordered item
    for (const auto& line : order) {
        records.push_back({
            BdbRecordType::GrabABotPlan,
            engine.export_grababot_plan(line.item_id, proto)
        });
    }

    // 3. NutritionalBom JSON record
    records.push_back({
        BdbRecordType::NutritionalBom,
        engine.generate_bom_report(order, true)
    });

    // 4. PowerSchedule JSON record
    records.push_back({
        BdbRecordType::PowerSchedule,
        scheduler.format_schedule_report(engine, order, true)
    });

    // 5. SophiesBakeries EquipmentStandard JSON record
    records.push_back({
        BdbRecordType::EquipmentStandard,
        standard.export_manifest(true)
    });

    std::vector<uint8_t> body;
    for (const auto& rec : records) {
        const auto* bytes = reinterpret_cast<const uint8_t*>(rec.payload.data());
        uint32_t rec_crc = compute_crc32(bytes, rec.payload.size());

        BdbRecordHeader rhdr{};
        rhdr.record_type = static_cast<uint16_t>(rec.type);
        rhdr.flags = 0;
        rhdr.payload_bytes = static_cast<uint32_t>(rec.payload.size());
        rhdr.record_crc32 = rec_crc;

        const auto* rhdr_bytes = reinterpret_cast<const uint8_t*>(&rhdr);
        body.insert(body.end(), rhdr_bytes, rhdr_bytes + sizeof(BdbRecordHeader));
        body.insert(body.end(), bytes, bytes + rec.payload.size());
    }

    auto now_sec = static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::system_clock::now().time_since_epoch()).count());

    BdbFileHeader fhdr{};
    std::memcpy(fhdr.magic, kBdbMagic, 8);
    fhdr.version = 1;
    fhdr.record_count = static_cast<uint32_t>(records.size());
    fhdr.created_epoch_sec = now_sec;
    fhdr.payload_crc32 = compute_crc32(body.data(), body.size());
    fhdr.reserved = 0;

    std::ofstream out(output_path, std::ios::binary);
    if (!out) throw std::runtime_error("Failed to open output .bdb file: " + output_path);

    out.write(reinterpret_cast<const char*>(&fhdr), sizeof(BdbFileHeader));
    out.write(reinterpret_cast<const char*>(body.data()), static_cast<std::streamsize>(body.size()));
    if (!out) throw std::runtime_error("Failed while writing .bdb file: " + output_path);
}

std::string BdbExporter::inspect_archive(const std::string& bdb_path) {
    std::ifstream in(bdb_path, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open .bdb archive: " + bdb_path);

    BdbFileHeader fhdr{};
    in.read(reinterpret_cast<char*>(&fhdr), sizeof(BdbFileHeader));
    if (!in || std::memcmp(fhdr.magic, kBdbMagic, 8) != 0) {
        throw std::runtime_error("Invalid .bdb magic header in: " + bdb_path);
    }

    std::vector<uint8_t> body(
        (std::istreambuf_iterator<char>(in)),
        std::istreambuf_iterator<char>());

    uint32_t actual_body_crc = compute_crc32(body.data(), body.size());
    if (actual_body_crc != fhdr.payload_crc32) {
        throw std::runtime_error("CRC32 mismatch in .bdb archive body!");
    }

    std::ostringstream oss;
    oss << "=== BriansDB (.bdb) Culinary & Robotics Archive Summary ===\n"
        << "File:          " << bdb_path << "\n"
        << "Format Ver:    v" << fhdr.version << " | Records: " << fhdr.record_count
        << " | Body Bytes: " << body.size() << " B\n"
        << "Integrity:     CRC32 VERIFIED (0x" << std::hex << std::uppercase
        << fhdr.payload_crc32 << std::dec << ")\n\n";

    size_t offset = 0;
    for (uint32_t i = 0; i < fhdr.record_count; ++i) {
        if (offset + sizeof(BdbRecordHeader) > body.size()) {
            throw std::runtime_error("Truncated record header in .bdb archive.");
        }
        BdbRecordHeader rhdr{};
        std::memcpy(&rhdr, body.data() + offset, sizeof(BdbRecordHeader));
        offset += sizeof(BdbRecordHeader);

        if (offset + rhdr.payload_bytes > body.size()) {
            throw std::runtime_error("Truncated record payload in .bdb archive.");
        }
        uint32_t rec_crc = compute_crc32(body.data() + offset, rhdr.payload_bytes);
        if (rec_crc != rhdr.record_crc32) {
            throw std::runtime_error("Record CRC32 mismatch at index " + std::to_string(i));
        }

        oss << "  Record #" << (i + 1) << ": " << std::left << std::setw(20)
            << record_type_name(rhdr.record_type)
            << " | " << std::right << std::setw(6) << rhdr.payload_bytes << " bytes"
            << " | CRC32=0x" << std::hex << std::uppercase << rhdr.record_crc32 << std::dec << "\n";

        offset += rhdr.payload_bytes;
    }

    return oss.str();
}

} // namespace bdd
