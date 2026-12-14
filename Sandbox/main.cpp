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

    constexpr int kWindowCount = 4;

    for (int i = 0; i < kWindowCount; ++i) {
        std::string                    title = "DS Window #" + std::to_string(i + 1);

        ds::platform::window_init_info info{};
        info.callback            = &OnWindowEvent;
        info.userdata            = reinterpret_cast<void *>(static_cast<intptr_t>(i + 1));
        info.title               = title;
        info.x                   = 120 + (i % 2) * 520;
        info.y                   = 100 + (i / 2) * 340;
        info.width               = 480;
        info.height              = 300;
        info.flags               = SDL_WINDOW_RESIZABLE;

        ds::platform::window win = ds::platform::create_window(&info);
        if (!win.is_valid()) {
            std::printf("Failed to create window %d\n", i + 1);
        }
    }

    flecs::world world;
    ds::ecs::register_transform_components(world);
    ds::ecs::register_transform_systems(world);

    flecs::entity camera = ds::ecs::create_transform_entity(world, "MainCamera", { 0.0f, 2.0f, 10.0f });
    auto          q      = world.query<const ds::ecs::LocalTransform, const ds::ecs::WorldTransform>();
    q.each([](flecs::entity e, const ds::ecs::LocalTransform& local, const ds::ecs::WorldTransform&) {
        // e has both LocalTransform and WorldTransform attached
        ds::Log::Info("[Entity {} ID:{}]: has camera attached", e.name().c_str(), e.id());
    });
    ds::ecs::destroy_entity_by_id(world, camera.id());

    bool running = true;
    while (running && ds::platform::active_window_count() > 0) {
        DSInputManager.prepare_for_new_frame();

        SDL_Event event{};
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        ds::platform::cleanup_closed_windows();
        SDL_Delay(16);
    }

    ds::platform::destroy_all_windows();
    SDL_Quit();
    ds::Log::Shutdown();
    return 0;
}