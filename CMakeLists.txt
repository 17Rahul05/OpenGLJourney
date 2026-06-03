cmake_minimum_required(VERSION 3.10)
project(OpenGL)

# Use C++ 17 (standard for modern development)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXE_LINKER_FLAGS "-static-libgcc -static-libstdc++ -static")

# 1. Add GLFW (We tell CMake to go inside the submodule and build it)
add_subdirectory(external/glfw)

# 2. Tell the compiler where to find the header files (.h)
# This is like giving the compiler a map so it doesn't get "file not found" errors.
include_directories(external/glfw/include)
include_directories(external/glad/include)
include_directories(include)
include_directories(external/imgui)
include_directories(external/assimp/include)

# Define IMGUI_SOURCES to keep executable definitions clean
set(IMGUI_SOURCES
    external/imgui/imgui.cpp
    external/imgui/imgui_demo.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/imgui_impl_glfw.cpp
    external/imgui/imgui_impl_opengl3.cpp
)

# 3. Define the Executable for Chapter 1
add_executable(chapter1 src/main.cpp src/stb_image.cpp external/glad/src/glad.c ${IMGUI_SOURCES})

# 4. Linking (The most important part)
target_link_libraries(chapter1 glfw ${CMAKE_SOURCE_DIR}/external/assimp/lib/libassimp.dll.a)
if(WIN32)
    target_link_libraries(chapter1 opengl32)
endif()

add_custom_command(TARGET chapter1 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/shaders"
        "${CMAKE_CURRENT_BINARY_DIR}/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/external/assimp/lib/libassimp-6.dll"
        "${CMAKE_CURRENT_BINARY_DIR}/libassimp-6.dll"
    COMMENT "Copying shaders and assimp dll to build directory..."
)

# 5. Define the Executable for Chapter 2
add_executable(chapter2 src/chapter2.cpp src/stb_image.cpp external/glad/src/glad.c ${IMGUI_SOURCES})

# 6. Linking Chapter 2
target_link_libraries(chapter2 glfw ${CMAKE_SOURCE_DIR}/external/assimp/lib/libassimp.dll.a)
if(WIN32)
    target_link_libraries(chapter2 opengl32)
endif()

add_custom_command(TARGET chapter2 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/shaders"
        "${CMAKE_CURRENT_BINARY_DIR}/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/external/assimp/lib/libassimp-6.dll"
        "${CMAKE_CURRENT_BINARY_DIR}/libassimp-6.dll"
    COMMENT "Copying shaders and assimp dll to build directory for chapter2..."
)


if(WIN32)
    set(OPENGL_LIBRARIES opengl32)
endif()

# 7. Define the Executable for Chapter 3
add_executable(Chapter3 src/chapter3.cpp src/stb_image.cpp external/glad/src/glad.c ${IMGUI_SOURCES}
    src/Mesh.cpp
    src/Model.cpp)

target_include_directories(Chapter3 PRIVATE external/imgui external/assimp/include)

target_link_libraries(Chapter3 glfw ${OPENGL_LIBRARIES} ${CMAKE_CURRENT_SOURCE_DIR}/external/assimp/lib/libassimp.dll.a)

add_custom_command(TARGET Chapter3 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/shaders"
        "${CMAKE_CURRENT_BINARY_DIR}/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/models"
        "${CMAKE_CURRENT_BINARY_DIR}/models"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/external/assimp/lib/libassimp-6.dll"
        "${CMAKE_CURRENT_BINARY_DIR}/libassimp-6.dll"
    COMMENT "Copying shaders, models, and assimp dll to build directory for Chapter3..."
)