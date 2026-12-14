#include "script_component.h"

namespace ds::scripting {

void
ScriptCommandQueue::push(const ScriptCommand& cmd) {
    std::lock_guard<std::mutex> lock(mutex);
    commands.push_back(cmd);
}

void
ScriptCommandQueue::flush(flecs::world& world) {
    std::vector<ScriptCommand> local_cmds;
    {
        std::lock_guard<std::mutex> lock(mutex);
        local_cmds.swap(commands);
    }

    for (const auto& cmd : local_cmds) {
        if (cmd.type == ScriptCommand::Type::SetPosition) {
            flecs::entity e = world.entity(cmd.target);
            if (e.is_alive() && e.has<ds::ecs::LocalTransform>()) {
                auto *t = e.try_get_mut<ds::ecs::LocalTransform>();
                if (t) {
                    ds::ecs::set_position(*t, cmd.vec3_value);
                }
            }
        } else if (cmd.type == ScriptCommand::Type::DestroyEntity) {
            flecs::entity e = world.entity(cmd.target);
            if (e.is_alive()) {
                e.destruct();
            }
        }
    }
}

void
register_script_systems(flecs::world& world) {
    world.component<ScriptComponent>("ds::scripting::ScriptComponent");
    world.component<MainThreadScript>("ds::scripting::MainThreadScript");
    world.component<ScriptWorkerThread>("ds::scripting::ScriptWorkerThread");

    // 1. Main-thread scripts: safe for UI, camera, input, or synchronous engine calls
    world.system<ScriptComponent, ds::ecs::LocalTransform>("MainThreadScriptSystem")
        .with<MainThreadScript>()
        .kind(flecs::OnUpdate)
        .each([](flecs::entity e, ScriptComponent& sc, ds::ecs::LocalTransform& local) {
            sc.elapsed += e.world().delta_time();
            if (sc.on_update) {
                sc.on_update(e, &local, e.world().delta_time());
            }
        });
}
} // namespace ds::scripting