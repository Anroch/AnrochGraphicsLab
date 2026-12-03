add_executable(003_shaders
    main.cpp
    ${PROJECT_SOURCE_DIR}/dependencies/glad/src/glad.c
)

target_include_directories(003_shaders PRIVATE
    ${PROJECT_SOURCE_DIR}/dependencies/glad/include
)

target_link_libraries(003_shaders PRIVATE glfw)
