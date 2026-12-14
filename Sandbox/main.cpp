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
        ds::Log::Info("[Window {}] Escape pressed.\n", index);
    }

    return true;
}

std::vector<ds::platform::window> windows;

} // namespace

int
main(int argc, char *argv[]) {
    // std::cout << "Sandbox;\n";
    // // ds::print_funny("Hello from Sanbox through engine's code.");
    // ds::Log::Init();
    // // ds::Log::Info("Engine initialized! Version: {}.{}", 0, 1);
    // // ds::Log::Warn("Low memory warning: {} MB left", 128);
    // // ds::Log::Error("Failed to load shader: {}", "default.hlsl");

    // constexpr int kWindowCount = 4; // Change to 2 to test two windows
    // // std::vector<ds::platform::window> windows;
    // windows.reserve(kWindowCount);

    // for (int i = 0; i < kWindowCount; ++i) {
    //     std::string                    title = "DS Window #" + std::to_string(i + 1);

    //     ds::platform::window_init_info info{};
    //     info.callback            = &OnWindowEvent;
    //     info.userdata            = reinterpret_cast<void *>(static_cast<intptr_t>(i + 1));
    //     info.title               = title;
    //     info.x                   = 120 + (i % 2) * 520;
    //     info.y                   = 100 + (i / 2) * 340;
    //     info.width               = 480;
    //     info.height              = 300;
    //     info.flags               = SDL_WINDOW_RESIZABLE;

    //     ds::platform::window win = ds::platform::create_window(&info);
    //     if (!win.is_valid()) {
    //         std::printf("Failed to create window %d\n", i + 1);
    //         continue;
    //     }
    //     windows.push_back(win);
    // }

    // bool running = true;
    // while (running && !windows.empty()) {
    //     DSInputManager.prepare_for_new_frame();

    //     SDL_Event event{};
    //     while (SDL_PollEvent(&event)) {
    //         if (event.type == SDL_EVENT_QUIT) {
    //             running = false;
    //         }
    //     }

    //     // Remove any closed windows from the active list
    //     for (size_t i = 0; i < windows.size(); ++i) {
    //         if (windows[i].is_closed() && windows[i].is_valid()) {
    //             ds::platform::destroy_window(windows[i].get_id());
    //             windows.erase(windows.begin() + static_cast<std::ptrdiff_t>(i));
    //         } else if (DSInputManager.was_key_down(windows[i].get_sdl_id(), ds::input::keys::escape)) {
    //             ds::Log::Info("[Window {}] Escape pressed.\n", i);
    //         }
    //     }

    //     SDL_Delay(16);
    // }

    // for (const auto& win : windows) {
    //     if (win.is_valid()) {
    //         ds::platform::destroy_window(win.get_id());
    //     }
    // }

    // SDL_Quit();

    // // ASSERT(0 == 1);
    // ds::Log::Shutdown();
    // return 0;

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