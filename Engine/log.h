#pragma once
#include "engine_defines.h"
#include <format>
#include <string_view>

namespace ds {
class DS_API Log {
  public:
    static void Init();
    static void Shutdown();

    static void Info(std::string_view msg);
    static void Warn(std::string_view msg);
    static void Error(std::string_view msg);

    // C++20 std::format helpers (header-only templates, safe across DLL boundary)
    template <typename... Args> static void Info(std::format_string<Args...> fmt, Args&&...args) {
        Info(std::format(fmt, std::forward<Args>(args)...));
    }

    template <typename... Args> static void Warn(std::format_string<Args...> fmt, Args&&...args) {
        Warn(std::format(fmt, std::forward<Args>(args)...));
    }

    template <typename... Args> static void Error(std::format_string<Args...> fmt, Args&&...args) {
        Error(std::format(fmt, std::forward<Args>(args)...));
    }
};
} // namespace ds