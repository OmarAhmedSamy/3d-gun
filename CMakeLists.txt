
cmake_minimum_required(VERSION 3.20)

project(FirstOpenGL LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 CONFIG REQUIRED)

add_executable(FirstOpenGL
    src/main.cpp
    src/Application.cpp
    src/Math.cpp
    src/Mesh.cpp
    src/Part.cpp
    src/Pistol.cpp
    src/Shader.cpp
    external/glad/src/glad.c
)

target_include_directories(FirstOpenGL PRIVATE
    external/glad/include
)

target_link_libraries(FirstOpenGL PRIVATE
    glfw
    opengl32
)
