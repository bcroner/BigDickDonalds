cmake_minimum_required(VERSION 3.20)
project(BigDickDonalds VERSION 1.5.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(bdd_engine
    src/engine/culinary_engine.cpp
    src/engine/sophies_standard.cpp
    src/engine/power_scheduler.cpp
    src/engine/bdb_exporter.cpp
    src/menu/menu_builder.cpp
    src/menu/ingredient_library.cpp
    src/menu/routine_library.cpp
    src/menu/burger_chains.cpp
    src/menu/hot_dog_and_mexican_chains.cpp
    src/menu/chicken_chains.cpp
    src/menu/sandwich_and_pizza_chains.cpp
    src/menu/world_seafood_and_sweets_chains.cpp
)
target_include_directories(bdd_engine PUBLIC include)

add_executable(bdd_cli src/main.cpp)
target_link_libraries(bdd_cli PRIVATE bdd_engine)

enable_testing()
add_executable(bdd_tests tests/test_engine.cpp)
target_link_libraries(bdd_tests PRIVATE bdd_engine)
add_test(NAME CulinaryEngineTests COMMAND bdd_tests)
