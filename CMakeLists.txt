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

# 3. Define the Executable
# We are combining your main.cpp and the GLAD source file into one program.
add_executable(${PROJECT_NAME} src/main.cpp src/stb_image.cpp external/glad/src/glad.c)

# 4. Linking (The most important part)
# This connects the compiled "logic" of GLFW and the Windows OpenGL drivers to your app.
target_link_libraries(${PROJECT_NAME} glfw)
if(WIN32)
    target_link_libraries(${PROJECT_NAME} opengl32)
endif()

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/shaders"
        "${CMAKE_CURRENT_BINARY_DIR}/shaders"
    COMMENT "Copying shaders to build directory..."
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/container.jpg"
        "${CMAKE_CURRENT_BINARY_DIR}/container.jpg"
    COMMENT "Copying container.jpg to build directory..."
)