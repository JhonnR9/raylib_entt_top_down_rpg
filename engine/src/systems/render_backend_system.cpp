//
// Created by jhone on 20/08/2025.
//

#include "engine/systems/render_backend_system.h"

#include <cstring>
#include "rlgl.h"
#include "engine/components/components.h"
#include <entt/entt.hpp>

RenderBackendSystem::RenderBackendSystem(entt::registry *registry): System(registry) {
}

/*
       All vertices having been already ready for renderer this includes view model and projection except the z position
*/
void RenderBackendSystem::run(float dt) {
    std::unordered_map<DrawGroupKey, DrawGroup, DrawGroupKeyHash> groups;
    groups.clear();

    const auto view = registry->view<rpg::DrawCall>();

    for (auto [entity, draw_call] : view.each()) {
        if (draw_call.vertices.empty())
            continue;

        draw_call.was_drawn = false; // reset por frame

        DrawGroupKey key{draw_call.texture_id, draw_call.shader_id};

        auto it = groups.find(key);
        if (it == groups.end()) {
            DrawGroup g;
            g.texture_id = draw_call.texture_id;
            g.shader_id  = draw_call.shader_id;

            g.vertices.reserve(draw_call.vertices.size());
            it = groups.emplace(key, std::move(g)).first;
        }

        auto &bucket = it->second.vertices;
        const auto oldSize = bucket.size();
        bucket.resize(oldSize + draw_call.vertices.size());
        std::memcpy(bucket.data() + oldSize,
                    draw_call.vertices.data(),
                    draw_call.vertices.size() * sizeof(rpg::Vertex));

        draw_call.was_drawn = true;
    }

    std::vector<DrawGroup*> ordered;
    ordered.reserve(groups.size());
    for (auto &val : groups | std::views::values)
        ordered.push_back(&val);

    std::ranges::sort(ordered, [](const DrawGroup *a, const DrawGroup *b) {
        if (a->shader_id != b->shader_id)
            return a->shader_id < b->shader_id;
        return a->texture_id < b->texture_id;
    });

    for (const DrawGroup *g : ordered) {
        if (g->vertices.empty())
            continue;

        rlSetShader(this->get_shader(g->shader_id)); // TODO load from ShaderComponent in constructor  and map this
        rlSetTexture(this->get_texture(g->texture_id)); // TODO load from TextureAtlasComponent and map this

        rlBegin(RL_QUADS);
        rlNormal3f(0.0f, 0.0f, 1.0f);
        for (const auto &[vertex, texCoord, color] : g->vertices) {
            rlColor4ub(color.r, color.g, color.b, color.a);
            rlTexCoord2f(texCoord.u, texCoord.v);
            rlVertex3f(vertex.x, vertex.y, vertex.z);
        }
        rlEnd();
    }

    rlSetTexture(0);
}

