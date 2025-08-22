//
// Created by jhone on 20/08/2025.
//

#include "engine/systems/render_backend_system.h"

#include <cstring>
#include "rlgl.h"
#include "engine/components/components.h"

namespace rpg {
    rpg::RenderBackendSystem::RenderBackendSystem(entt::registry *registry): System(registry) {
    }

    // Vertices are pre-transformed to screen space, except for their final Z position (depth)
    void rpg::RenderBackendSystem::run(float dt) {
        std::unordered_map<rpg::DrawGroupKey, rpg::DrawGroup> drawGroups;

        for (const auto view = registry->view<rpg::DrawCall>();
             auto [entity, draw_call]: view.each()) {
            if (draw_call.vertices.empty()) continue;

            draw_call.was_drawn = false; // reset por frame

            DrawGroupKey key{draw_call.texture_id, draw_call.shader};

            auto it = drawGroups.find(key);
            if (it == drawGroups.end()) {
                DrawGroup g;
                g.texture_id = draw_call.texture_id;
                g.shader = draw_call.shader;

                g.vertices.reserve(draw_call.vertices.size());
                it = drawGroups.emplace(key, std::move(g)).first;
            }

            auto &bucket = it->second.vertices;
            const auto oldSize = bucket.size();
            bucket.resize(oldSize + draw_call.vertices.size());
            std::memcpy(bucket.data() + oldSize,
                        draw_call.vertices.data(),
                        draw_call.vertices.size() * sizeof(rpg::Vertex));

            draw_call.was_drawn = true;
        }

        std::vector<DrawGroup *> ordered;
        ordered.reserve(drawGroups.size());
        for (auto &val: drawGroups | std::views::values)
            ordered.push_back(&val);

        std::ranges::sort(ordered, [](const DrawGroup *draw_group_a, const DrawGroup *draw_group_b) {
            if (draw_group_a->shader->id != draw_group_b->shader->id)
                return draw_group_a->shader->id < draw_group_b->shader->id;
            return draw_group_a->texture_id < draw_group_b->texture_id;
        });

        for (const DrawGroup *draw_group: ordered) {
            if (draw_group->vertices.empty())
                continue;

            rlSetShader(draw_group->shader->id, draw_group->shader->locs);
            rlSetTexture(draw_group->texture_id);
            rlBegin(RL_QUADS);
            rlNormal3f(0.0f, 0.0f, 1.0f);
            for (const auto &[vertex, texCoord, color]: draw_group->vertices) {
                rlColor4ub(color.r, color.g, color.b, color.a);
                rlTexCoord2f(texCoord.u, texCoord.v);
                rlVertex3f(vertex.x, vertex.y, vertex.z);
            }
            rlEnd();
        }

        rlSetTexture(0);
    }
}
