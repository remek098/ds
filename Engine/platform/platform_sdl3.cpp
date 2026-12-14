#include "window.h"
#include "core/input/input_system.h"
#include <unordered_map>
#include <vector>

namespace ds::platform {

namespace {

// Simple slot-based storage; replace with your custom free_list when ready
std::vector<window_info>                   windows;
std::vector<id::id_t>                      free_slots;
std::unordered_map<SDL_WindowID, id::id_t> sdl_to_id;
bool                                       event_watch_installed{ false };

id::id_t
alloc_slot() {
    if (!free_slots.empty()) {
        const id::id_t idx = free_slots.back();
        free_slots.pop_back();
        windows[idx]        = window_info{};
        windows[idx].active = true;
        return idx;
    }
    const id::id_t idx = static_cast<id::id_t>(windows.size());
    windows.emplace_back();
    windows[idx].active = true;
    return idx;
}

SDL_WindowID
extract_window_id(const SDL_Event *event) {
    if (!event) return 0;
    if (event->type >= SDL_EVENT_WINDOW_FIRST && event->type <= SDL_EVENT_WINDOW_LAST) {
        return event->window.windowID;
    }
    switch (event->type) {
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP:
        return event->key.windowID;
    case SDL_EVENT_MOUSE_MOTION:
        return event->motion.windowID;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP:
        return event->button.windowID;
    case SDL_EVENT_MOUSE_WHEEL:
        return event->wheel.windowID;
    default:
        return 0;
    }
}

bool SDLCALL
internal_event_watch(void * /*userdata*/, SDL_Event *event) {
    const SDL_WindowID sdl_id = extract_window_id(event);
    id::id_t           idx    = 0;
    if (sdl_id != 0 && find_id_by_sdl_id(sdl_id, idx)) {
        window_info& info = windows[idx];
        ASSERT(info.active && info.sdl_window != nullptr);

        if (event->type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
            info.is_closed = true;
        } else if (event->type == SDL_EVENT_WINDOW_RESIZED || event->type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
            int w = 0, h = 0;
            SDL_GetWindowSizeInPixels(info.sdl_window, &w, &h);
            info.width  = w;
            info.height = h;
        } else if (event->type == SDL_EVENT_WINDOW_MOVED) {
            int wx = 0, wy = 0;
            SDL_GetWindowPosition(info.sdl_window, &wx, &wy);
            info.x = wx;
            info.y = wy;
        }

        if (info.callback) {
            info.callback(info.userdata, event);
        }
    }
    return true;
}

void
ensure_sdl_initialized() {
    if (!SDL_WasInit(SDL_INIT_VIDEO)) {
        const bool ok = SDL_Init(SDL_INIT_VIDEO);
        ASSERT(ok);
    }
    if (!event_watch_installed) {
        event_watch_installed = SDL_AddEventWatch(internal_event_watch, nullptr);
        ASSERT(event_watch_installed);
    }
}

void
resize_window(window_id id, u32 width, u32 height) {
    window_info& info = get_window_from_id(id);
    SDL_SetWindowSize(info.sdl_window, static_cast<int>(width), static_cast<int>(height));
    int w = 0, h = 0;
    SDL_GetWindowSizeInPixels(info.sdl_window, &w, &h);
    info.width  = w;
    info.height = h;
}

void
set_window_fullscreen(window_id id, bool is_fullscreen) {
    window_info& info = get_window_from_id(id);
    if (info.is_fullscreen != is_fullscreen) {
        info.is_fullscreen = is_fullscreen;
        SDL_SetWindowFullscreen(info.sdl_window, is_fullscreen);
    }
}

bool
is_window_fullscreen(window_id id) {
    return get_window_from_id(id).is_fullscreen;
}

void *
get_window_handle(window_id id) {
    return get_window_from_id(id).sdl_window;
}

void
set_window_caption(window_id id, const wchar_t *caption) {
    window_info& info = get_window_from_id(id);
    if (!caption) {
        SDL_SetWindowTitle(info.sdl_window, "");
        return;
    }
#if defined(_WIN32)
    const int needed = WideCharToMultiByte(CP_UTF8, 0, caption, -1, nullptr, 0, nullptr, nullptr);
    if (needed > 0) {
        std::string utf8(static_cast<size_t>(needed), '\0');
        WideCharToMultiByte(CP_UTF8, 0, caption, -1, utf8.data(), needed, nullptr, nullptr);
        SDL_SetWindowTitle(info.sdl_window, utf8.c_str());
    }
#else
    char utf8[512]{};
    std::wcstombs(utf8, caption, sizeof(utf8) - 1);
    SDL_SetWindowTitle(info.sdl_window, utf8);
#endif
}

math::v4_u32
get_window_size(window_id id) {
    const window_info& info = get_window_from_id(id);
    return { static_cast<u32>(info.x),
             static_cast<u32>(info.y),
             static_cast<u32>(info.x + info.width),
             static_cast<u32>(info.y + info.height) };
}

bool
is_window_closed(window_id id) {
    return get_window_from_id(id).is_closed;
}

} // anonymous namespace

window_info&
get_window_from_id(window_id id) {
    const id::id_t idx = id::index(id);
    ASSERT(idx < windows.size() && windows[idx].active && windows[idx].sdl_window != nullptr);
    return windows[idx];
}

bool
find_id_by_sdl_id(SDL_WindowID sdl_id, id::id_t& out_idx) {
    const auto it = sdl_to_id.find(sdl_id);
    if (it == sdl_to_id.end()) {
        return false;
    }
    out_idx = it->second;
    return true;
}

window
create_window(const window_init_info *const init_info /* = nullptr */) {
    ensure_sdl_initialized();

    const int             width   = (init_info && init_info->width > 0) ? init_info->width : 1920;
    const int             height  = (init_info && init_info->height > 0) ? init_info->height : 1080;
    const int             x       = init_info ? init_info->x : SDL_WINDOWPOS_CENTERED;
    const int             y       = init_info ? init_info->y : SDL_WINDOWPOS_CENTERED;

    const SDL_WindowFlags flags   = init_info ? init_info->flags : SDL_WINDOW_RESIZABLE;
    const char           *title   = (init_info && !init_info->title.empty()) ? init_info->title.data() : "DS Engine";

    SDL_Window           *sdl_win = nullptr;
    if (init_info && init_info->parent) {
        SDL_PropertiesID props = SDL_CreateProperties();
        SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, title);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_X_NUMBER, x);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_Y_NUMBER, y);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, width);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, height);
        SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_FLAGS_NUMBER, flags);
        SDL_SetPointerProperty(props, SDL_PROP_WINDOW_CREATE_PARENT_POINTER, init_info->parent);
        sdl_win = SDL_CreateWindowWithProperties(props);
        SDL_DestroyProperties(props);
    } else {
        sdl_win = SDL_CreateWindow(title, width, height, flags);
        if (sdl_win && x != SDL_WINDOWPOS_CENTERED && y != SDL_WINDOWPOS_CENTERED) {
            SDL_SetWindowPosition(sdl_win, x, y);
        }
    }

    if (!sdl_win) {
        return {};
    }

    const id::id_t slot = alloc_slot();
    window_info&   info = windows[slot];
    info.id             = window_id{ slot };
    info.sdl_window     = sdl_win;
    info.sdl_id         = SDL_GetWindowID(sdl_win);
    info.callback       = init_info ? init_info->callback : nullptr;
    info.userdata       = init_info ? init_info->userdata : nullptr;
    info.x              = x;
    info.y              = y;

    int px_w = 0, px_h = 0;
    SDL_GetWindowSizeInPixels(sdl_win, &px_w, &px_h);
    info.width             = px_w;
    info.height            = px_h;

    sdl_to_id[info.sdl_id] = slot;

    DSInputManager.register_window(info.sdl_window);
    ds::Log::Info("[Window {}] created.", slot);
    return window{ info.id, info.sdl_id };
}

void
destroy_window(window_id id) {
    const id::id_t idx = id::index(id);
    ASSERT(idx < windows.size() && windows[idx].active);
    window_info& info = windows[idx];

    if (info.sdl_id != 0) {
        sdl_to_id.erase(info.sdl_id);
    }
    if (info.sdl_window) {
        DSInputManager.unregister_window(info.sdl_window);
        SDL_DestroyWindow(info.sdl_window);
        info.sdl_window = nullptr;
        info.id         = window_id{ id::invalid_id };
    }
    info.active = false;
    free_slots.push_back(idx);
    ds::Log::Info("[Window {}] destroyed.", idx);
}

size_t
active_window_count() {
    size_t count = 0;
    for (const auto& info : windows) {
        if (info.active && info.sdl_window != nullptr) {
            ++count;
        }
    }
    return count;
}

void
cleanup_closed_windows() {
    for (size_t i = 0; i < windows.size(); ++i) {
        if (windows[i].active && windows[i].is_closed) {
            destroy_window(windows[i].id);
        }
    }
}

void
destroy_all_windows() {
    for (size_t i = 0; i < windows.size(); ++i) {
        if (windows[i].active) {
            destroy_window(windows[i].id);
        }
    }
}

#if defined(_WIN32)
HWND
GetWin32HWND(SDL_Window *win) {
    if (!win) return nullptr;
    const SDL_PropertiesID props = SDL_GetWindowProperties(win);
    return static_cast<HWND>(SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr));
}
#endif

// `window` class definitions (matching your INCLUDE_WINDOW_CPP style)
void
window::set_fullscreen(bool is_fullscreen) const {
    ASSERT(is_valid());
    set_window_fullscreen(id_, is_fullscreen);
}

bool
window::is_fullscreen() const {
    ASSERT(is_valid());
    return is_window_fullscreen(id_);
}

void *
window::handle() const {
    ASSERT(is_valid());
    return get_window_handle(id_);
}

void
window::set_caption(const wchar_t *caption) const {
    ASSERT(is_valid());
    set_window_caption(id_, caption);
}

math::v4_u32
window::size() const {
    ASSERT(is_valid());
    return get_window_size(id_);
}

void
window::resize(u32 width, u32 height) const {
    ASSERT(is_valid());
    resize_window(id_, width, height);
}

u32
window::width() const {
    const math::v4_u32 s = size();
    return s.z - s.x;
}

u32
window::height() const {
    const math::v4_u32 s = size();
    return s.w - s.y;
}

bool
window::is_closed() const {
    ASSERT(is_valid());
    return is_window_closed(id_);
}

} // namespace ds::platform