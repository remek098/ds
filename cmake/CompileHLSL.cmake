# # set(DS_SHADER_OUTPUT_DIR "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/shaders")

# # find_program(DXC_EXECUTABLE dxc)

# # # Usage:
# # #   ds_compile_hlsl(SOURCE_FILE PROFILE OUT_EXT TARGET_API)
# # #   TARGET_API: "dxil" or "spirv"
# # function(ds_compile_hlsl SOURCE_FILE PROFILE OUT_EXT TARGET_API)
# #     if(NOT DXC_EXECUTABLE)
# #         message(FATAL_ERROR "dxc not found in PATH. Install DirectX Shader Compiler or set DXC_EXECUTABLE.")
# #     endif()

# #     get_filename_component(SHADER_NAME "${SOURCE_FILE}" NAME_WLE)
# #     set(OUT_FILE "${DS_SHADER_OUTPUT_DIR}/${SHADER_NAME}${OUT_EXT}")

# #     set(DXC_ARGS
# #         -T "${PROFILE}"
# #         -E main
# #         -Fo "${OUT_FILE}"
# #         "${SOURCE_FILE}"
# #     )

# #     if(TARGET_API STREQUAL "spirv")
# #         list(PREPEND DXC_ARGS -spirv)
# #     endif()

# #     add_custom_command(
# #         OUTPUT "${OUT_FILE}"
# #         COMMAND "${CMAKE_COMMAND}" -E make_directory "${DS_SHADER_OUTPUT_DIR}"
# #         COMMAND "${DXC_EXECUTABLE}" ${DXC_ARGS}
# #         DEPENDS "${SOURCE_FILE}"
# #         COMMENT "Compiling HLSL (${TARGET_API}): ${SOURCE_FILE} -> ${OUT_FILE}"
# #         VERBATIM
# #     )

# #     set(DS_COMPILED_SHADERS ${DS_COMPILED_SHADERS} "${OUT_FILE}" PARENT_SCOPE)
# # endfunction()


# set(DS_SHADER_OUTPUT_DIR "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/shaders" CACHE PATH "Output directory for compiled HLSL shaders")
# set(DS_SHADER_DEP_DIR "${CMAKE_CURRENT_BINARY_DIR}/shader_deps")
# set(DS_HLSL_SHADER_MODEL "6_6" CACHE STRING "Minimum HLSL Shader Model version (e.g. 6_6, 6_7, 6_8)")

# find_program(DXC_EXECUTABLE dxc)

# # Usage:
# #   ds_compile_hlsl(SOURCE_FILE STAGE_PREFIX OUT_EXT TARGET_API)
# #   STAGE_PREFIX: "vs", "ps", "cs", "gs", "hs", "ds", "ms", "as", "lib"
# #   TARGET_API:   "dxil" or "spirv"
# function(ds_compile_hlsl SOURCE_FILE STAGE_PREFIX OUT_EXT TARGET_API)
#     if(NOT DXC_EXECUTABLE)
#         message(FATAL_ERROR "dxc not found in PATH. Install DirectX Shader Compiler or set DXC_EXECUTABLE.")
#     endif()

#     set(PROFILE "${STAGE_PREFIX}_${DS_HLSL_SHADER_MODEL}")

#     # Preserve relative path under Engine/shaders (if inside CMAKE_CURRENT_SOURCE_DIR/shaders)
#     file(RELATIVE_PATH REL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/shaders" "${SOURCE_FILE}")
#     get_filename_component(REL_DIR "${REL_PATH}" DIRECTORY)
#     get_filename_component(SHADER_NAME "${SOURCE_FILE}" NAME_WLE)

#     if(REL_DIR)
#         set(OUT_DIR "${DS_SHADER_OUTPUT_DIR}/${REL_DIR}")
#         set(DEP_DIR "${DS_SHADER_DEP_DIR}/${REL_DIR}")
#     else()
#         set(OUT_DIR "${DS_SHADER_OUTPUT_DIR}")
#         set(DEP_DIR "${DS_SHADER_DEP_DIR}")
#     endif()

#     set(OUT_FILE "${OUT_DIR}/${SHADER_NAME}${OUT_EXT}")
#     set(DEP_FILE "${DEP_DIR}/${SHADER_NAME}${OUT_EXT}.d")

#     # set(DXC_ARGS
#     #     -T "${PROFILE}"
#     #     -E main
#     #     -I "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
#     #     -MD
#     #     -MF "${DEP_FILE}"
#     #     -Fo "${OUT_FILE}"
#     #     "${SOURCE_FILE}"
#     # )

#     # if(TARGET_API STREQUAL "spirv")
#     #     list(PREPEND DXC_ARGS -spirv)
#     # endif()

#     # add_custom_command(
#     #     OUTPUT "${OUT_FILE}"
#     #     DEPFILE "${DEP_FILE}"
#     #     COMMAND "${CMAKE_COMMAND}" -E make_directory "${OUT_DIR}" "${DEP_DIR}"
#     #     COMMAND "${DXC_EXECUTABLE}" ${DXC_ARGS}
#     #     DEPENDS "${SOURCE_FILE}"
#     #     COMMENT "Compiling HLSL (${PROFILE}, ${TARGET_API}): ${REL_PATH}"
#     #     VERBATIM
#     # )

#     set(DXC_ARGS
#         -T "${PROFILE}"
#         -E main
#         -I "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
#         -Fo "${OUT_FILE}"
#         "${SOURCE_FILE}"
#     )

#     if(TARGET_API STREQUAL "spirv")
#         list(PREPEND DXC_ARGS -spirv)
#     endif()

#     add_custom_command(
#         OUTPUT "${OUT_FILE}"
#         COMMAND "${CMAKE_COMMAND}" -E make_directory "${OUT_DIR}"
#         COMMAND "${DXC_EXECUTABLE}" ${DXC_ARGS}
#         DEPENDS "${SOURCE_FILE}"
#         COMMENT "Compiling HLSL (${PROFILE}, ${TARGET_API}): ${REL_PATH}"
#         VERBATIM
#     )

#     set(DS_COMPILED_SHADERS ${DS_COMPILED_SHADERS} "${OUT_FILE}" PARENT_SCOPE)
#     message(STATUS "HLSL OUT_FILE: ${OUT_FILE}")
# endfunction()

set(DS_SHADER_OUTPUT_DIR "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/shaders" CACHE PATH "Output directory for compiled HLSL shaders")
set(DS_HLSL_SHADER_MODEL "6_6" CACHE STRING "Minimum HLSL Shader Model version (e.g. 6_6, 6_7, 6_8)")

# Try PATH first, then Vulkan SDK / common locations (useful on Linux & Windows)
find_program(DXC_EXECUTABLE
    NAMES dxc
    HINTS
        "$ENV{VULKAN_SDK}/bin"
        "/usr/local/bin"
)

# Collect all .hlsli include files so editing any header triggers shader recompilation
file(GLOB_RECURSE DS_HLSL_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/*.hlsli"
)

# Usage:
#   ds_compile_hlsl(SOURCE_FILE STAGE_PREFIX OUT_EXT TARGET_API)
#   STAGE_PREFIX: "vs", "ps", "cs", "gs", "hs", "ds", "ms", "as", "lib"
#   TARGET_API:   "dxil" or "spirv"
function(ds_compile_hlsl SOURCE_FILE STAGE_PREFIX OUT_EXT TARGET_API)
    if(NOT DXC_EXECUTABLE)
        message(FATAL_ERROR "dxc not found in PATH. Install DirectX Shader Compiler or set DXC_EXECUTABLE.")
    endif()

    set(PROFILE "${STAGE_PREFIX}_${DS_HLSL_SHADER_MODEL}")

    # Preserve relative path under Engine/shaders (if inside CMAKE_CURRENT_SOURCE_DIR/shaders)
    file(RELATIVE_PATH REL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/shaders" "${SOURCE_FILE}")
    get_filename_component(REL_DIR "${REL_PATH}" DIRECTORY)
    get_filename_component(SHADER_NAME "${SOURCE_FILE}" NAME_WLE)

    if(REL_DIR)
        set(OUT_DIR "${DS_SHADER_OUTPUT_DIR}/${REL_DIR}")
    else()
        set(OUT_DIR "${DS_SHADER_OUTPUT_DIR}")
    endif()

    set(OUT_FILE "${OUT_DIR}/${SHADER_NAME}${OUT_EXT}")

    set(DXC_ARGS
        -T "${PROFILE}"
        -E main
        -I "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
        -Fo "${OUT_FILE}"
        "${SOURCE_FILE}"
    )

    if(TARGET_API STREQUAL "spirv")
        list(PREPEND DXC_ARGS -spirv)
    endif()

    add_custom_command(
        OUTPUT "${OUT_FILE}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${OUT_DIR}"
        COMMAND "${DXC_EXECUTABLE}" ${DXC_ARGS}
        DEPENDS "${SOURCE_FILE}" ${DS_HLSL_HEADERS}
        COMMENT "Compiling HLSL (${PROFILE}, ${TARGET_API}): ${REL_PATH}"
        VERBATIM
    )

    set(DS_COMPILED_SHADERS ${DS_COMPILED_SHADERS} "${OUT_FILE}" PARENT_SCOPE)
endfunction()