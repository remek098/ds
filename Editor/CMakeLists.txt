# add_executable(Editor
#     main.cpp
# )

# target_link_libraries(Editor PRIVATE Engine)

# # Copy SDL3 shared library next to the executable on Windows/Linux if built as shared
# add_custom_command(TARGET Editor POST_BUILD
#     COMMAND ${CMAKE_COMMAND} -E copy_if_different
#     $<TARGET_FILE:SDL3::SDL3>
#     $<TARGET_FILE_DIR:Editor>
# )

add_executable(Editor main.cpp)
target_link_libraries(Editor PRIVATE Engine)

# Automatically copies Engine.dll, SDL3.dll, and any future DLLs next to Editor.exe
# add_custom_command(TARGET Editor POST_BUILD
#     COMMAND ${CMAKE_COMMAND} -E copy_if_different
#     $<TARGET_RUNTIME_DLLS:Editor>
#     $<TARGET_FILE_DIR:Editor>
#     COMMAND_EXPAND_LISTS
# )