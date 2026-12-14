#include <iostream>
#include <vector>
#include <string>
#include "engine.h"

namespace {

bool
OnWindowEvent(void *userdata, SDL_Event *event) {
    if (!event) return true;

    const int index = static_cast<int>(reinterpret_cast<intptr_t>(userdata));

    if (event->type == SDL_EVENT_WINDOW_RESIZED) {
        ds::Log::Info("[Window {}] Resized -> {}x{}\n", index, event->window.data1, event->window.data2);
    } else if (event->type == SDL_EVENT_WINDOW_FOCUS_GAINED) {
        ds::Log::Info("[Window {}] Focus gained\n", index);
    } else if (event->type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
        ds::Log::Info("[Window {}] Close requested\n", index);
    }

    DSInputManager.handle_event(*event);

    if (DSInputManager.was_key_down(event->window.windowID, ds::input::keys::escape)) {
        ds::Log::Info("[Window {}] Escape pressed. Closing window...\n", index);
        const ds::id::id_t         slot = static_cast<ds::id::id_t>(index - 1);
        ds::platform::window_info& info = ds::platform::get_window_from_id(ds::platform::window_id{ slot });
        if (info.active) {
            info.is_closed = true;
        }
    }

    return true;
}

std::vector<ds::platform::window> windows;

} // namespace

int
main(int argc, char *argv[]) {
    std::cout << "Sandbox;\n";
    ds::Log::Init();

    constexpr int kWindowCount = 1;

    for (int i = 0; i < kWindowCount; ++i) {
        std::string                    title = "DS Window #" + std::to_string(i + 1);

        ds::platform::window_init_info info{};
        info.callback            = &OnWindowEvent;
        info.userdata            = reinterpret_cast<void *>(static_cast<intptr_t>(i + 1));
        info.title               = title;
        info.x                   = 120 + (i * 80);
        info.y                   = 100 + (i * 80);
        info.width               = 1280; // 480;
        info.height              = 960;  // 300;
        info.flags               = SDL_WINDOW_RESIZABLE;

        ds::platform::window win = ds::platform::create_window(&info);
        if (!win.is_valid()) {
            std::printf("Failed to create window %d\n", i + 1);
        }
    }

    flecs::world world;
    ds::ecs::register_transform_components(world);
    ds::ecs::register_transform_systems(world);

    ds::scripting::ScriptCommandQueue cmd_queue;
    ds::scripting::register_script_systems(world);
    ds::scripting::DedicatedScriptRunner script_runner(world, cmd_queue);

    // Main-thread scripted entity
    flecs::entity player = ds::ecs::create_transform_entity(world, "Player", { 0.0f, 0.0f, 0.0f });
    player
        .set<ds::scripting::ScriptComponent>({ 101,
                                               [](flecs::entity e, ds::ecs::LocalTransform *local, f32 dt) {
                                                   // #if defined(_WIN32)
                                                   //                   Beep(880, 80); // Blocks only the dedicated
                                                   //                   script thread for 80 ms, not the main loop
                                                   // #endif
                                                   static f32 beep_timer = 0.0f;
                                                   beep_timer += dt;

                                                   if (beep_timer >= 2.0f) {
                                                       beep_timer = 0.0f;
#if defined(_WIN32)
                                                       MessageBeep(MB_OK);
#endif
                                                   }

                                                   if (local) {
                                                       ds::math::v3 p = local->position;
                                                       p.z -= 2.0f * dt;
                                                       ds::ecs::set_position(*local, p);
                                                   }
                                               } })
        .add<ds::scripting::MainThreadScript>();

    // Dedicated script-thread entity
    flecs::entity npc = ds::ecs::create_transform_entity(world, "NPC_01", { 5.0f, 0.0f, 0.0f });
    npc.set<ds::scripting::ScriptComponent>({ 202, nullptr }).add<ds::scripting::ScriptWorkerThread>();

    flecs::entity camera = ds::ecs::create_transform_entity(world, "MainCamera", { 0.0f, 2.0f, 10.0f });
    auto          q      = world.query<const ds::ecs::LocalTransform, const ds::ecs::WorldTransform>();
    q.each([](flecs::entity e, const ds::ecs::LocalTransform& local, const ds::ecs::WorldTransform&) {
        // e has both LocalTransform and WorldTransform attached
        ds::Log::Info("[Entity {} ID:{}]: has camera attached", e.name().c_str(), e.id());
    });

    u64  last_ns = SDL_GetTicksNS();
    bool running = true;
    while (running && ds::platform::active_window_count() > 0) {
        const u64 now_ns = SDL_GetTicksNS();
        f32       dt     = static_cast<f32>(now_ns - last_ns) / 1'000'000'000.0f;
        last_ns          = now_ns;

        // Optional clamp so breakpoints or window moves don't cause huge simulation jumps
        if (dt > 0.1f) {
            dt = 0.1f;
        }

        DSInputManager.prepare_for_new_frame();

        SDL_Event event{};
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        script_runner.dispatch_frame(dt);
        script_runner.wait_and_apply(dt); // Applies queued component/entity mutations on main thread
        world.progress(dt);               // Runs MainThreadScriptSystem + UpdateTransformMatrices

        ds::platform::cleanup_closed_windows();
        SDL_Delay(16);
    }

    ds::ecs::destroy_entity_by_id(world, player.id());
    ds::ecs::destroy_entity_by_id(world, npc.id());
    ds::ecs::destroy_entity_by_id(world, camera.id());

    ds::platform::destroy_all_windows();
    SDL_Quit();
    ds::Log::Shutdown();
    return 0;
}