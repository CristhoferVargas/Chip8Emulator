
cmake_minimum_required(VERSION 3.20)

project(Chip8Emulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)

add_executable(Chip8Emulator
    src/main.cpp
    src/chip8.cpp
    src/draw.cpp
    src/AudioSystem.cpp
    src/miniaudio.cpp
)

target_link_libraries(Chip8Emulator PRIVATE
    OpenGL::GL
    glfw
    glad::glad
)

target_include_directories(Chip8Emulator PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)