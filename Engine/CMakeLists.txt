file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)

# Configure Flecs before adding the submodule subdirectory
set(FLECS_STATIC OFF CACHE BOOL "" FORCE)
set(FLECS_SHARED ON CACHE BOOL "" FORCE)
set(FLECS_TESTS OFF CACHE BOOL "" FORCE)

# Adjust path if /vendor/flecs is at the repo root vs. inside /Engine/vendor/flecs
add_subdirectory("${CMAKE_SOURCE_DIR}/vendor/flecs" "${CMAKE_BINARY_DIR}/vendor/flecs")

# Build Engine as a shared library (.dll on Windows, .so on Linux, .dylib on macOS)
add_library(Engine SHARED ${ENGINE_SOURCES})

# Define DS_ENGINE_BUILD_DLL only while compiling Engine itself
target_compile_definitions(Engine PRIVATE DS_ENGINE_BUILD_DLL)

target_include_directories(Engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/sdl/include
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/assimp/include
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/flecs/include
)

if(WIN32)
    target_link_libraries(Engine
        PRIVATE
            d3d12
            dxgi
            dxguid
            # dxcompiler # Uncomment if compiling HLSL -> DXIL at runtime
    )
endif()

target_link_libraries(Engine
    PUBLIC
        SDL3::SDL3
        imgui
        flecs::flecs
    PRIVATE
        assimp::assimp
        spdlog::spdlog
)

# HLSL Shaders compilation
include("${CMAKE_SOURCE_DIR}/cmake/CompileHLSL.cmake")

file(GLOB_RECURSE ENGINE_HLSL_SHADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/*.hlsl"
)

set(DS_COMPILED_SHADERS "")

if(WIN32)
    set(DS_SHADER_TARGET_API "dxil")
    set(DS_SHADER_EXT ".dxil")
else()
    set(DS_SHADER_TARGET_API "spirv")
    set(DS_SHADER_EXT ".spv")
endif()

foreach(SHADER IN LISTS ENGINE_HLSL_SHADERS)
    if(SHADER MATCHES "\\.(vert|vs)\\.hlsl$")
        ds_compile_hlsl("${SHADER}" "vs" "${DS_SHADER_EXT}" "${DS_SHADER_TARGET_API}")
    elseif(SHADER MATCHES "\\.(frag|ps)\\.hlsl$")
        ds_compile_hlsl("${SHADER}" "ps" "${DS_SHADER_EXT}" "${DS_SHADER_TARGET_API}")
    elseif(SHADER MATCHES "\\.(comp|cs)\\.hlsl$")
        ds_compile_hlsl("${SHADER}" "cs" "${DS_SHADER_EXT}" "${DS_SHADER_TARGET_API}")
    elseif(SHADER MATCHES "\\.(geom|gs)\\.hlsl$")
        ds_compile_hlsl("${SHADER}" "gs" "${DS_SHADER_EXT}" "${DS_SHADER_TARGET_API}")
    elseif(SHADER MATCHES "\\.(hull|hs)\\.hlsl$")
        ds_compile_hlsl("${SHADER}" "hs" "${DS_SHADER_EXT}" "${DS_SHADER_TARGET_API}")
    elseif(SHADER MATCHES "\\.(dom|ds)\\.hlsl$")
        ds_compile_hlsl("${SHADER}" "ds" "${DS_SHADER_EXT}" "${DS_SHADER_TARGET_API}")
    elseif(SHADER MATCHES "\\.(mesh|ms)\\.hlsl$")
        ds_compile_hlsl("${SHADER}" "ms" "${DS_SHADER_EXT}" "${DS_SHADER_TARGET_API}")
    elseif(SHADER MATCHES "\\.(amp|as)\\.hlsl$")
        ds_compile_hlsl("${SHADER}" "as" "${DS_SHADER_EXT}" "${DS_SHADER_TARGET_API}")
    elseif(SHADER MATCHES "\\.lib\\.hlsl$")
        ds_compile_hlsl("${SHADER}" "lib" "${DS_SHADER_EXT}" "${DS_SHADER_TARGET_API}")
    endif()
endforeach()

if(DS_COMPILED_SHADERS)
    add_custom_target(EngineShaders DEPENDS ${DS_COMPILED_SHADERS})
    add_dependencies(Engine EngineShaders)
endif()