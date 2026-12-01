add_executable(001_window
    main.cpp
    ${PROJECT_SOURCE_DIR}/dependencies/glad/src/glad.c
)

target_include_directories(001_window PRIVATE
    ${PROJECT_SOURCE_DIR}/dependencies/glad/include
)

target_link_libraries(001_window PRIVATE glfw)
