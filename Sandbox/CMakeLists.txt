# add_executable(Sandbox
#     main.cpp
# )

# # Link against Engine (matches add_library(Engine ...) in Engine/CMakeLists.txt)
# target_link_libraries(Sandbox PRIVATE Engine)

# # Copy SDL3.dll next to Sandbox.exe
# add_custom_command(TARGET Sandbox POST_BUILD
#     COMMAND ${CMAKE_COMMAND} -E copy_if_different
#     $<TARGET_FILE:SDL3::SDL3>
#     $<TARGET_FILE_DIR:Sandbox>
# )

add_executable(Sandbox main.cpp)
target_link_libraries(Sandbox PRIVATE Engine)

# Automatically copies Engine.dll, SDL3.dll, and any future DLLs next to Sandbox.exe
add_custom_command(TARGET Sandbox POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_RUNTIME_DLLS:Sandbox>
    $<TARGET_FILE_DIR:Sandbox>
    COMMAND_EXPAND_LISTS
)