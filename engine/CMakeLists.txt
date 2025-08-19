project(engine)

add_library(engine SHARED
        src/systems/camera_system.cpp
        src/systems/collision_detection_system.cpp
        src/systems/move_system.cpp
        src/systems/overlap_correction_system.cpp
        src/systems/shape_render_system.cpp
        src/systems/sprite_renderer_system.cpp
)


target_include_directories(engine PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/includes
        ${CMAKE_SOURCE_DIR}/external/entt-3.15.0/single_include
        ${CMAKE_SOURCE_DIR}/external/raylib/include
        ${CMAKE_SOURCE_DIR}/external/nlohmann/include

)

target_link_libraries(engine PRIVATE  entt nlohmann raylib)

target_compile_definitions(engine PRIVATE RESOURCE_PATH=\"${CMAKE_SOURCE_DIR}/game/resources\")

