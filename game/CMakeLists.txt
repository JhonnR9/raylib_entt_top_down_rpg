project(game)

add_executable(my_game
        src/main.cpp
        src/app.cpp
        src/factories/entities_factory.cpp
        src/scenes/my_scene.cpp
        src/systems/player_input_system.cpp
)

target_include_directories(my_game PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/engine/includes
)

# Recurses
target_compile_definitions(my_game PRIVATE RESOURCE_PATH=\"${CMAKE_SOURCE_DIR}/game/resources\")

# Linkin
target_link_libraries(my_game PRIVATE engine raylib)


add_custom_command(TARGET my_game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/external/raylib/lib/raylib.dll" "$<TARGET_FILE_DIR:my_game>"
)
