#pragma once

#include "input_types.h"
#include "common.h"
#include "SDL3/SDL_events.h"

#include <array>
#include <unordered_map>

namespace ds::input {
struct keyboard_state {
    std::array<bool, (u32)keys::count> current{};
    std::array<bool, (u32)keys::count> previous{};
};

struct mouse_state {
    std::array<bool, (u8)mouse_button::count> current{};
    std::array<bool, (u8)mouse_button::count> previous{};

    // optional: it's usually handy to store mouse positions/scroll here too
    f32 x{ 0.f };
    f32 y{ 0.f };
    f32 scroll_x{ 0.0f };
    f32 scroll_y{ 0.0f };
};

struct input_system_state {
    keyboard_state keyboard;
    mouse_state    mouse;
};

class DS_API input_manager {
  public:
    DISABLE_COPY_AND_MOVE(input_manager);

    static input_manager& get() {
        static input_manager instance;
        return instance;
    }

    // Window Lifecycle & Events
    void register_window(SDL_Window *window);
    void unregister_window(SDL_Window *window);
    void prepare_for_new_frame();
    void handle_event(const SDL_Event& event);

    // Keyboard Queries
    bool is_key_down(SDL_WindowID window_id, keys key) const;
    bool is_key_up(SDL_WindowID window_id, keys key) const;
    bool is_key_pressed(SDL_WindowID window_id, keys key) const;
    bool is_key_released(SDL_WindowID window_id, keys key) const;

    // Previous Frame Keyboard Queries (State during last frame)
    bool was_key_down(SDL_WindowID window_id, keys key) const;
    bool was_key_up(SDL_WindowID window_id, keys key) const;

    // Mouse Button Queries
    bool is_mouse_button_down(SDL_WindowID window_id, mouse_button button) const;
    bool is_mouse_button_up(SDL_WindowID window_id, mouse_button button) const;
    bool is_mouse_button_pressed(SDL_WindowID window_id, mouse_button button) const;
    bool is_mouse_button_released(SDL_WindowID window_id, mouse_button button) const;

    // Previous Frame Mouse Button Queries (State during last frame)
    bool was_mouse_button_down(SDL_WindowID window_id, mouse_button button) const;
    bool was_mouse_button_up(SDL_WindowID window_id, mouse_button button) const;

    // Mouse Coordinates & Scroll Getters
    f32 get_mouse_x(SDL_WindowID window_id) const;
    f32 get_mouse_y(SDL_WindowID window_id) const;
    f32 get_mouse_scroll_x(SDL_WindowID window_id) const;
    f32 get_mouse_scroll_y(SDL_WindowID window_id) const;

  private:
    input_manager()  = default;
    ~input_manager() = default;

    std::unordered_map<SDL_WindowID, input_system_state> window_states_;
};

} // namespace ds::input

#define DSInputManager ds::input::input_manager::get()

