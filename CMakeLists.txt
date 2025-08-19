
cmake_minimum_required(VERSION 3.31)
project(top_down_game)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Output binary
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Raylib
add_library(raylib SHARED IMPORTED)
set_target_properties(raylib PROPERTIES
        IMPORTED_IMPLIB "${CMAKE_CURRENT_SOURCE_DIR}/external/raylib/lib/libraylibdll.a"
        IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/external/raylib/lib/raylib.dll"
)
target_include_directories(raylib INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/external/raylib/include")

# EnTT
add_library(entt INTERFACE)
target_include_directories(entt INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/external/entt/single_include")

# nlohmann
add_library(nlohmann INTERFACE)
target_include_directories(nlohmann INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/external/nlohmann/include")

# stb_image
add_library(stb_image INTERFACE)
target_include_directories(stb_image INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/external/stb_image/include")

add_subdirectory(engine)
add_subdirectory(game)
add_subdirectory(tools/texture_packer)