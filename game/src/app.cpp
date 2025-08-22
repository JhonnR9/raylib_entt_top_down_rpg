// app.h
// Author: Jhone
// Created: 12/08/2024
// Purpose: Main application class for a 2D game using raylib and entt,
// managing the game loop, scene, and ECS systems.


#include "app.h"

#include <iostream>
#include <raylib.h>

#include "engine/systems/collision_detection_system.h"
#include "engine/systems/move_system.h"
#include "engine/systems/overlap_correction_system.h"
#include "engine/systems/shape_render_system.h"
#include "engine/systems/camera_system.h"
#include "engine/systems/render_backend_system.h"
#include "engine/systems/sprite_renderer_system.h"
#include "scenes/my_scene.h"
#include "systems/player_input_system.h"


namespace rpg {
    APP::APP() {
        SetConfigFlags(FLAG_WINDOW_RESIZABLE);
        SetTraceLogLevel(LOG_ERROR);
        InitWindow(800, 600, "raylib + entt - collision demo");
        SetTargetFPS(60);

        registry = std::make_unique<entt::registry>();
        scene = std::make_unique<MyScene>(registry.get());
        scene->init();

        add_system<PlayerInputSystem>();
        add_system<MoveSystem>();
        add_system<CollisionDetectionSystem>();
        add_system<OverlapCorrectionSystem>();

        const auto camera_system = add_system<CameraSystem>();
        camera = camera_system->get_camera();

        add_system<RenderSystem>(); //TODO make this work only shapes  and rename it
        add_system<SpriteRendererSystem>();
        add_system<RenderBackendSystem>();
    }

    APP::~APP() {
        CloseWindow();
    }

    template<typename T>
    T *APP::add_system() {
        static_assert(std::is_base_of_v<System, T>, "T must inherit from System");
        auto system = std::make_unique<T>(registry.get());
        T *ptr = system.get();
        systems.push_back(std::move(system));
        return ptr;
    }

    void APP::run() {
        while (!WindowShouldClose()) {
            BeginDrawing();
            ClearBackground(BLACK);

            BeginMode2D(*camera);
            for (const auto &system: systems) {
                system->run(GetFrameTime());
            }
            EndMode2D();
            DrawFPS(10, 10);

            EndDrawing();
        }
    }
} // rpg
