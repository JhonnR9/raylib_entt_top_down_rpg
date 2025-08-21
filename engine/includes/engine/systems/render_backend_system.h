//
// Created by jhone on 20/08/2025.
//

#ifndef RENDER_BACKEND_SYSTEM_H
#define RENDER_BACKEND_SYSTEM_H

#include "system.h"
#include "engine/components/components.h"

class RenderBackendSystem final : public rpg::System {
    template <class T>
    struct IdHash {
        std::size_t operator()(const T &v) const noexcept {
            if constexpr (std::is_enum_v<T>) {
                using U = std::underlying_type_t<T>;
                return std::hash<U>{}(static_cast<U>(v));
            } else {
                return std::hash<T>{}(v);
            }
        }
    };

    struct DrawGroupKey {
        rpg::TextureID texture_id{};
        rpg::ShaderID  shader_id{};

        bool operator==(const DrawGroupKey &o) const noexcept {
            return texture_id == o.texture_id &&
                   shader_id  == o.shader_id;
        }
    };

    struct DrawGroupKeyHash {
        std::size_t operator()(const DrawGroupKey &k) const noexcept {
            const auto h1 = IdHash<rpg::TextureID>{}(k.texture_id);
            const auto h2 = IdHash<rpg::ShaderID>{}(k.shader_id);

            // mix (FNV/boost-like)
            std::size_t seed = h1;
            seed ^= h2 + 0x9e3779b97f4a7c15ull + (seed << 6) + (seed >> 2);
            return seed;
        }
    };

    struct DrawGroup {
        rpg::TextureID texture_id{};
        rpg::ShaderID  shader_id{};
        rpg::ZOrder    z_order{};
        std::vector<rpg::Vertex> vertices;
    };

public:
    explicit RenderBackendSystem(entt::registry *registry);

    void run(float dt) override;
};

#endif //RENDER_BACKEND_SYSTEM_H
