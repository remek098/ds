#pragma once

#include "common.h"
#include "SDL3/SDL.h"

namespace ds::platform {
DEFINE_TYPED_ID(window_id)

using window_handle  = SDL_Window *;
using event_callback = bool (*)(void *userdata, SDL_Event *event); // matches SDL_EventFilter
struct window_info {
    window_id      id{ u32_invalid_id };
    SDL_Window    *sdl_window{ nullptr };
    SDL_WindowID   sdl_id{ 0 };
    event_callback callback{ nullptr };
    void          *userdata{ nullptr };
    int32_t        x{ 0 };
    int32_t        y{ 0 };
    int32_t        width{ 1920 };
    int32_t        height{ 1080 };
    bool           is_fullscreen{ false };
    bool           is_closed{ false };
    bool           active{ false };
};

class DS_API window {
  public:
    constexpr explicit window(window_id id, SDL_WindowID sdl_id) : id_{ id }, sdl_id_{ sdl_id } {}
    constexpr window() = default;

    constexpr window_id    get_id() const { return id_; }
    constexpr bool         is_valid() const { return id::is_valid(id_); }

    constexpr SDL_WindowID get_sdl_id() const { return sdl_id_; }
    constexpr void         set_sdl_id(u32 id) { sdl_id_ = id; }

    void                   set_fullscreen(bool is_fullscreen) const;
    bool                   is_fullscreen() const;

    void                  *handle() const;
    void                   set_caption(const wchar_t *caption) const;
    math::v4_u32           size() const;
    void                   resize(u32 width, u32 height) const;
    u32                    width() const;
    u32                    height() const;
    bool                   is_closed() const;

  private:
    // can have multiple windows to e.g. have multiple windows in editor to e.g. have model viewer, main renderer view
    // that shows game scene
    window_id    id_{ id::invalid_id };
    SDL_WindowID sdl_id_{ u32_invalid_id };
};

struct window_init_info {
    event_callback   callback{ nullptr };
    void            *userdata{ nullptr };
    window_handle    parent{ nullptr };
    std::string_view title{ "DS Engine" }; // SDL3 takes UTF-8 strings
    int32_t          x{ SDL_WINDOWPOS_CENTERED };
    int32_t          y{ SDL_WINDOWPOS_CENTERED };
    int32_t          width{ 1920 };
    int32_t          height{ 1080 };
    SDL_WindowFlags  flags{ SDL_WINDOW_RESIZABLE };
};

DS_API window       create_window(const window_init_info *const info = nullptr);
DS_API void         destroy_window(window_id id);

DS_API void         cleanup_closed_windows();
DS_API void         destroy_all_windows();
DS_API size_t       active_window_count();

DS_API window_info& get_window_from_id(window_id id);
DS_API bool         find_id_by_sdl_id(SDL_WindowID sdl_id, id::id_t& out_idx);

#if defined(_WIN32)
HWND GetWin32HWND(SDL_Window *win);
#endif

} // namespace ds::platform