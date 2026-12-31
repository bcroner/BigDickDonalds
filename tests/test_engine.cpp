#include "bdd/bdb_exporter.hpp"
#include "bdd/culinary_engine.hpp"
#include "bdd/power_scheduler.hpp"
#include "bdd/sophies_standard.hpp"
#include <cassert>
#include <cstdio>
#include <iostream>
#include <vector>

int main() {
    bdd::CulinaryEngine engine;
    bdd::SophiesBakeriesStandard standard;
    bdd::PowerScheduler scheduler;

    assert(engine.catalog().size() == 13);
    assert(standard.equipment_list().size() == 6);

    const std::vector<bdd::BomOrderItem> family_batch = {
        {"double_quarter_smash", 4},
        {"tallow_shoestring_fries", 4},
        {"butter_croissant_8pack", 1},
        {"mccafe_caramel_macchiato", 4}
    };

    const std::string test_bdb = "/tmp/bdd_test_batch.bdb";
    bdd::BdbExporter::export_batch_archive(test_bdb, engine, standard, scheduler, family_batch);
    auto summary = bdd::BdbExporter::inspect_archive(test_bdb);
    assert(summary.find("CRC32 VERIFIED") != std::string::npos);
    std::remove(test_bdb.c_str());

    std::cout << "All 13 recipes, SophiesBakeries standard, power scheduler, and .bdb CRC32 tests passed.\n";
    return 0;
}
