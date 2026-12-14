#pragma once

#if defined(_DEBUG) || defined(DEBUG)
// Explicitly set by MSVC Debug configurations or manual flags
#define DS_IS_DEBUG 1
#elif defined(NDEBUG)
// Standard release flag present
#define DS_IS_DEBUG 0
#elif defined(__OPTIMIZE__)
// GCC/Clang optimization flags are active (-O1, -O2, etc.) -> Treat as Release
#define DS_IS_DEBUG 0
#else
// Absolute fallback: If compiling raw without any flags, default to Debug for safety
#define DS_IS_DEBUG 1
#endif

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>
#endif // !defined(_WIN32)

#ifndef DISABLE_COPY
#define DISABLE_COPY(T)                                                                                                \
    explicit T(const T&)   = delete;                                                                                   \
    T& operator=(const T&) = delete;
#endif // !DISABLE_COPY

#ifndef DISABLE_MOVE
#define DISABLE_MOVE(T)                                                                                                \
    explicit T(T&&)   = delete;                                                                                        \
    T& operator=(T&&) = delete;
#endif // !DISABLE_COPY

#ifndef DISABLE_COPY_AND_MOVE
#define DISABLE_COPY_AND_MOVE(T)                                                                                       \
    DISABLE_COPY(T)                                                                                                    \
    DISABLE_MOVE(T)
#endif // !DISABLE_COPY_AND_MOVE

#define DEFAULT_WINDOW_WIDTH  1600
#define DEFAULT_WINDOW_HEIGHT 900

#include <memory>

template <typename T, typename Deleter = std::default_delete<T>>
using uptr = std::unique_ptr<T, Deleter>;

template <typename T>
using sptr = std::shared_ptr<T>;

// Optional convenience helpers matching std::make_unique and std::make_shared
template <typename T, typename... Args>
constexpr uptr<T> make_uptr(Args&&... args) {
    return std::make_unique<T>(std::forward<Args>(args)...);
}

template <typename T, typename... Args>
constexpr sptr<T> make_sptr(Args&&... args) {
    return std::make_shared<T>(std::forward<Args>(args)...);
}


#include "log.h"
#include "primitive_types.h"


#if defined(_MSC_VER)
#define DEBUGBREAK() __debugbreak()
#elif defined(__clang__) || defined(__GNUC__)
#define DEBUGBREAK() __builtin_debugtrap()
#else
#include <cstdlib>
#define DEBUGBREAK() std::abort()
#endif

#ifndef ASSERT_MSG
#if DS_IS_DEBUG
#define ASSERT_MSG(condition, ...)                                                                                     \
    do {                                                                                                               \
        if (!(condition)) {                                                                                            \
            ds::Log::Error("Assertion failed ({0}:{1}): {2}", __FILE__, __LINE__, #condition);                         \
            if constexpr (sizeof("" __VA_ARGS__) > 1) {                                                                \
                ds::Log::Error("{}", __VA_ARGS__);                                                                     \
            }                                                                                                          \
            DEBUGBREAK();                                                                                              \
        }                                                                                                              \
    } while (0)

#define ASSERT(condition) ASSERT_MSG(condition, "")

#else
#define ASSERT_MSG(condition, ...) ((void)0)
#define ASSERT(condition)          ((void)0)
#endif // !DS_IS_DEBUG
#endif // !ASSERT_MSG

#include "core/input/input_types.h"
#include "core/entity/id.h"
#include "utilities/math.h"

#include "platform/window.h"