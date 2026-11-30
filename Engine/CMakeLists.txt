file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)

# Build Engine as a shared library (.dll on Windows, .so on Linux, .dylib on macOS)
add_library(Engine SHARED ${ENGINE_SOURCES})

# Define DS_ENGINE_BUILD_DLL only while compiling Engine itself
target_compile_definitions(Engine PRIVATE DS_ENGINE_BUILD_DLL)

target_include_directories(Engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(Engine
    PUBLIC
        SDL3::SDL3
        imgui
    PRIVATE
        assimp::assimp
        spdlog::spdlog
)

