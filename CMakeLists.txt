cmake_minimum_required(VERSION 3.20)
project(BigDickDonalds VERSION 0.9.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(bdd_engine
    src/engine/culinary_engine.cpp
    src/engine/sophies_standard.cpp
    src/engine/power_scheduler.cpp
    src/engine/bdb_exporter.cpp
)
target_include_directories(bdd_engine PUBLIC include)

add_executable(bdd_cli src/main.cpp)
target_link_libraries(bdd_cli PRIVATE bdd_engine)

enable_testing()
add_executable(bdd_tests tests/test_engine.cpp)
target_link_libraries(bdd_tests PRIVATE bdd_engine)
add_test(NAME CulinaryEngineTests COMMAND bdd_tests)
