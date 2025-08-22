//
// Created by jhone on 12/08/2025.
//

#ifndef APP_H
#define APP_H
#include <memory>
#include <vector>

#include "raylib.h"
#include "entt/entt.hpp"
#include "engine/scenes/scene.h"

#include "engine/systems/system.h"

namespace rpg {
    class APP {
        std::unique_ptr<Scene> scene;
        std::vector<std::unique_ptr<System>> systems;
        std::unique_ptr<entt::registry> registry;
        Camera2D *camera;

        template<typename T> T* add_system();
    public:
        APP();

        ~APP();

        void run();
    };

} // rpg

#endif //APP_H
