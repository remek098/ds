#include "input_system.h"

namespace ds::input {
void
input_manager::register_window(SDL_Window *window) {
    SDL_WindowID id     = SDL_GetWindowID(window);
    window_states_[id] = input_system_state{};
}

void
input_manager::unregister_window(SDL_Window *window) {
    SDL_WindowID id = SDL_GetWindowID(window);
    window_states_.erase(id);
}

void
input_manager::prepare_for_new_frame() {
    for (auto& [id, state] : window_states_) {
        state.keyboard.previous = state.keyboard.current;
        state.mouse.previous    = state.mouse.current;
        state.mouse.scroll_x    = 0.0f;
        state.mouse.scroll_y    = 0.0f;
    }
}

// --- KEYBOARD QUERIES ---

bool
input_manager::is_key_down(SDL_WindowID window_id, keys key) const {
    auto it = window_states_.find(window_id);
    if (it != window_states_.end() && key < keys::count) {
        return it->second.keyboard.current[(u32)key];
    }
    return false;
}

bool
input_manager::is_key_up(SDL_WindowID window_id, keys key) const {
    return !is_key_down(window_id, key);
}

bool
input_manager::is_key_pressed(SDL_WindowID window_id, keys key) const {
    auto it = window_states_.find(window_id);
    if (it != window_states_.end() && key < keys::count) {
        return it->second.keyboard.current[(u32)key] && !it->second.keyboard.previous[(u32)key];
    }
    return false;
}

bool
input_manager::is_key_released(SDL_WindowID window_id, keys key) const {
    auto it = window_states_.find(window_id);
    if (it != window_states_.end() && key < keys::count) {
        return !it->second.keyboard.current[(u32)key] && it->second.keyboard.previous[(u32)key];
    }
    return false;
}

// --- MOUSE BUTTON QUERIES ---

bool
input_manager::is_mouse_button_down(SDL_WindowID window_id, mouse_button button) const {
    auto it = window_states_.find(window_id);
    if (it != window_states_.end() && button >= mouse_button::left && button < mouse_button::count) {
        return it->second.mouse.current[(u8)button];
    }
    return false;
}

bool
input_manager::is_mouse_button_up(SDL_WindowID window_id, mouse_button button) const {
    return !is_mouse_button_down(window_id, button);
}

bool
input_manager::is_mouse_button_pressed(SDL_WindowID window_id, mouse_button button) const {
    auto it = window_states_.find(window_id);
    if (it != window_states_.end() && button >= mouse_button::left && button < mouse_button::count) {
        return it->second.mouse.current[(u8)button] && !it->second.mouse.previous[(u8)button];
    }
    return false;
}

bool
input_manager::is_mouse_button_released(SDL_WindowID window_id, mouse_button button) const {
    auto it = window_states_.find(window_id);
    if (it != window_states_.end() && button >= mouse_button::left && button < mouse_button::count) {
        return !it->second.mouse.current[(u8)button] && it->second.mouse.previous[(u8)button];
    }
    return false;
}

// --- MOUSE POSITION & SCROLL GETTERS ---

f32
input_manager::get_mouse_x(SDL_WindowID window_id) const {
    auto it = window_states_.find(window_id);
    return (it != window_states_.end()) ? it->second.mouse.x : 0.0f;
}

f32
input_manager::get_mouse_y(SDL_WindowID window_id) const {
    auto it = window_states_.find(window_id);
    return (it != window_states_.end()) ? it->second.mouse.y : 0.0f;
}

f32
input_manager::get_mouse_scroll_x(SDL_WindowID window_id) const {
    auto it = window_states_.find(window_id);
    return (it != window_states_.end()) ? it->second.mouse.scroll_x : 0.0f;
}

f32
input_manager::get_mouse_scroll_y(SDL_WindowID window_id) const {
    auto it = window_states_.find(window_id);
    return (it != window_states_.end()) ? it->second.mouse.scroll_y : 0.0f;
}

// --- PREVIOUS FRAME KEYBOARD QUERIES ---

bool
input_manager::was_key_down(SDL_WindowID window_id, keys key) const {
    auto it = window_states_.find(window_id);
    if (it != window_states_.end() && key < keys::count) {
        return it->second.keyboard.previous[(u32)key];
    }
    return false;
}

bool
input_manager::was_key_up(SDL_WindowID window_id, keys key) const {
    return !was_key_down(window_id, key);
}

// --- PREVIOUS FRAME MOUSE BUTTON QUERIES ---

bool
input_manager::was_mouse_button_down(SDL_WindowID window_id, mouse_button button) const {
    u8 mbutton = (u8)button;
    auto it = window_states_.find(window_id);
    if (it != window_states_.end() && mbutton >= 0 && button < mouse_button::count) {
        return it->second.mouse.previous[mbutton];
    }
    return false;
}

bool
input_manager::was_mouse_button_up(SDL_WindowID window_id, mouse_button button) const {
    return !was_mouse_button_down(window_id, button);
}

void
input_manager::handle_event(const SDL_Event& event) {
    switch (event.type) {
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP: {
        auto it = window_states_.find(event.key.windowID);
        if (it != window_states_.end()) {
            // NOTE: our keys and mouse_button enum classes are basically copy paste from SDL
            bool is_pressed = (event.type == SDL_EVENT_KEY_DOWN);
            if (event.key.scancode < SDL_SCANCODE_COUNT) {
                it->second.keyboard.current[event.key.scancode] = is_pressed;
                // ds::Log::Info("Key {0} pressed: {1}", (u32)event.key.scancode, is_pressed);
            }
        }
        break;
    }
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP: {
        auto it = window_states_.find(event.button.windowID);
        if (it != window_states_.end()) {
            // NOTE: our keys and mouse_button enum classes are basically copy paste from SDL
            bool is_pressed = (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN);
            s32  btn        = event.button.button - 1; // SDL buttons start at 1
            if (btn >= 0 && btn < (u8)mouse_button::count) {
                it->second.mouse.current[btn] = is_pressed;
                // ds::Log::Info("Button {} pressed: {}", event.button.button, is_pressed);
            }
        }
        break;
    }
    case SDL_EVENT_MOUSE_MOTION: {
        auto it = window_states_.find(event.motion.windowID);
        if (it != window_states_.end()) {
            it->second.mouse.x = event.motion.x;
            it->second.mouse.y = event.motion.y;
        }
        break;
    }
    case SDL_EVENT_MOUSE_WHEEL: {
        auto it = window_states_.find(event.wheel.windowID);
        if (it != window_states_.end()) {
            it->second.mouse.scroll_x = event.wheel.x;
            it->second.mouse.scroll_y = event.wheel.y;
        }
        break;
    }
    }
}
} // namespace ds::input