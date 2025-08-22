#ifndef RENDER_BACKEND_SYSTEM_H
#define RENDER_BACKEND_SYSTEM_H

#include "system.h"
#include "engine/components/components.h"
#include <unordered_map>
#include <vector>

namespace rpg {
    // --- DrawGroupKey ---
    struct DrawGroupKey {
        unsigned int texture_id{};
        Shader* shader{};

        bool operator==(const DrawGroupKey& other) const noexcept {
            return texture_id == other.texture_id &&
                   shader->id == other.shader->id;
        }
    };

    // --- DrawGroup ---
    struct DrawGroup {
        unsigned int texture_id{};
        Shader* shader{};
        std::vector<Vertex> vertices;
    };

} // namespace rpg

// --- Specialization of std::hash for DrawGroupKey ---
// NOTE: Must be in namespace std
template<>
struct std::hash<rpg::DrawGroupKey> {
    std::size_t operator()(const rpg::DrawGroupKey& key) const noexcept {
        return std::hash<unsigned int>()(key.texture_id) ^
               (std::hash<unsigned int>()(key.shader->id) << 1);
    }
};

namespace rpg {

    class RenderBackendSystem final : public rpg::System {

    public:
        explicit RenderBackendSystem(entt::registry* registry);

        void run(float dt) override;
    };

} // namespace rpg

#endif // RENDER_BACKEND_SYSTEM_H
