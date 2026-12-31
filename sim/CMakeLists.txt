cmake_minimum_required(VERSION 3.20)
project(BigDickDonaldsKitchenSim VERSION 1.5.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)

set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/imgui)

add_library(imgui_glfw_gl STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui_glfw_gl PUBLIC ${IMGUI_DIR} ${IMGUI_DIR}/backends)
target_link_libraries(imgui_glfw_gl PUBLIC glfw OpenGL::GL)

add_library(bdd_engine_sim STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/engine/culinary_engine.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/engine/sophies_standard.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/engine/power_scheduler.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/engine/bdb_exporter.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/menu/menu_builder.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/menu/ingredient_library.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/menu/routine_library.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/menu/burger_chains.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/menu/hot_dog_and_mexican_chains.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/menu/chicken_chains.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/menu/sandwich_and_pizza_chains.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/menu/world_seafood_and_sweets_chains.cpp
)
target_include_directories(bdd_engine_sim PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)

add_executable(bdd_kitchen_sim main.cpp)
target_link_libraries(bdd_kitchen_sim PRIVATE imgui_glfw_gl bdd_engine_sim glfw OpenGL::GL)
if(APPLE)
    target_compile_definitions(bdd_kitchen_sim PRIVATE GL_SILENCE_DEPRECATION)
endif()
