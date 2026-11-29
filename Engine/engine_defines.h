#pragma once

#if defined(_WIN32)
    #if defined(DS_ENGINE_BUILD_DLL)
        #define DS_API __declspec(dllexport)
    #else
        #define DS_API __declspec(dllimport)
    #endif
#else
    #define DS_API __attribute__((visibility("default")))
#endif