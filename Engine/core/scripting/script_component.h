#pragma once

#include <cstdint>
#include <mutex>
#include <vector>
#include <flecs.h>
#include "common.h"
#include "core/entity/transform_component.h"

namespace ds::scripting {

struct ScriptContext {
    f32             delta_time{ 0.0f };
    flecs::entity_t entity_id{ 0 };
};

using ScriptUpdateFn = void (*)(flecs::entity e, ds::ecs::LocalTransform *local, f32 dt);

struct DS_API ScriptComponent {
    u32            script_id{ 0 };
    ScriptUpdateFn on_update{ nullptr };
    float          elapsed{ 0.0f };
};

// Routing tags
struct MainThreadScript {};
struct ScriptWorkerThread {};

// Deferred commands produced by off-thread scripts and applied on main thread
struct ScriptCommand {
    enum class Type : u8 {
        SetPosition,
        DestroyEntity
    };

    Type            type{};
    flecs::entity_t target{ 0 };
    ds::math::v3    vec3_value{ 0.0f, 0.0f, 0.0f };
};

struct DS_API ScriptCommandQueue {
    std::mutex                 mutex;
    std::vector<ScriptCommand> commands;

    void                       push(const ScriptCommand& cmd);
    void                       flush(flecs::world& world);
};

void DS_API register_script_systems(flecs::world& world);

} // namespace ds::scripting