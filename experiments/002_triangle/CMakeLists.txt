add_executable(002_triangle
    main.cpp
    ${PROJECT_SOURCE_DIR}/dependencies/glad/src/glad.c
)

target_include_directories(002_triangle PRIVATE
    ${PROJECT_SOURCE_DIR}/dependencies/glad/include
)

target_link_libraries(002_triangle PRIVATE glfw)
