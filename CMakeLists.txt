cmake_minimum_required(VERSION 3.20)

project(glProject1 LANGUAGES C CXX)


set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find OpenGL.
find_package(OpenGL REQUIRED)

# Find GLFW.
find_package(glfw3 3.3 REQUIRED)

find_package(glm CONFIG REQUIRED)

# Compile GLAD.
add_library(glad STATIC
    external/glad/src/gl.c
)

# Make GLAD headers available.
target_include_directories(glad PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include"
)

# Build the game.
add_executable(opengl_demo
    src/main.cpp
    src/game.cpp
    src/shader.cpp
    src/texture.cpp
    src/resource_manager.cpp
    src/sprite_renderer.cpp
    src/game_object.cpp
    src/game_level.cpp
    src/ball_object.cpp
)

# Make the shader directory available to the C++ files.

target_compile_definitions(opengl_demo PRIVATE
    "SHADER_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/shaders\""
    "TEXTURE_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/textures\""
    "LEVEL_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/levels\""
)

# Link graphics libraries.
target_link_libraries(opengl_demo PRIVATE
    glfw
    glad
    OpenGL::GL
    glm::glm
)