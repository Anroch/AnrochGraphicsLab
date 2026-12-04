cmake_minimum_required(VERSION 4.0)

project(AnrochGraphicsLab
    VERSION 0.1
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


include(FetchContent)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.5.1
    )
    
    FetchContent_MakeAvailable(glfw)


    add_subdirectory(experiments/001_window)
    add_subdirectory(experiments/002_triangle)
    add_subdirectory(experiments/003_shaders)
