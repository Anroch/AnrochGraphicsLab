#include <iostream>
#include <cmath>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void processInput(GLFWwindow *window);

int main()
{

    // initialize glfw
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create window
    GLFWwindow *window = glfwCreateWindow(800, 600, "Making a Triangle", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }

    // Add window to current context
    glfwMakeContextCurrent(window);

    // Check glad
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // update framwbuffer size by calling your defined function
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // VERTEX SHADER

    // define coordinates
    float vertices[] = {
        0.5f, 0.5f, 0.0f,   // top right rect
        0.5f, -0.5f, 0.0f,  // bottom right rect
        -0.5f, -0.5f, 0.0f, // bottom left rect
        -0.5f, 0.5f, 0.0f,  // top left rect
        -0.8f, -0.5f, 0.0f, // trapeze bottom left
        0.8f, -0.5f, 0.0f   // trapeze bottom right
    };

    unsigned int indices[] = {
        0, 1, 3, // first triangle
        1, 2, 3, // second triangle
        2, 3, 4, // third triangle
        0, 1, 5  // fourth triangle
    };

    // shader source code
    const char *vertexShaderSource = "#version 460 core\n"
                                     "layout (location = 0) in vec3 aPos;\n"
                                     "void main()\n"
                                     "{\n"
                                     "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
                                     "}\0";

    // create the vertex shader
    unsigned int vertexShader;
    vertexShader = glCreateShader(GL_VERTEX_SHADER);

    // attach shader source code to previously generated shader
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    // compile shader
    glCompileShader(vertexShader);

    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n"
                  << infoLog << std::endl;
    }

    // FRAGMENT SHADER
    const char *fragmentShaderSource = "#version 460 core\n"
                                       "out vec4 FragColor;\n"
                                       "uniform vec4 ourColor;\n"
                                       "void main()\n"
                                       "{\n"
                                       "    FragColor = ourColor;\n"
                                       "}\0";

    // create fragment shader
    unsigned int fragmentShader;
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

    // attach fragment shader source code to created shader
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);

    // compile fragment shader
    glCompileShader(fragmentShader);

    int fragSuccess;
    char fragInfoLog[512];
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &fragSuccess);
    if (!fragSuccess)
    {
        glGetShaderInfoLog(fragmentShader, 512, NULL, fragInfoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n"
                  << fragInfoLog << std::endl;
    }

    // SHADER PROGRAM

    // create shader program
    unsigned int shaderProgram;
    shaderProgram = glCreateProgram();

    // attach shaders and link them to program
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    // delete shader objects (no longer needed since they are linked)
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // Initialization
    // VBO
    unsigned int VBO;
    // generate vertex buffer object
    glGenBuffers(1, &VBO);
    // VAO
    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    // EBO
    unsigned int EBO;
    glGenBuffers(1, &EBO);

    // polygon mode gl_line/gl_fill
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    // bind vertex array
    glBindVertexArray(VAO);
    // copy vertex data into buffer memory
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    // EBO copy data
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // tell opengl how to intepret the vertex data
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    // get uniform ourColor location

    // main cycle
    while (!glfwWindowShouldClose(window))
    {
        // inputs
        processInput(window);

        glClearColor(0.01f, 0.01f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // activate the shader
        glUseProgram(shaderProgram);

        // update uniform color
        float timeValue = glfwGetTime();
        float greenValue = (sin(timeValue) / 2.0) + 0.5f;
        int vertexColorLocation = glGetUniformLocation(shaderProgram, "ourColor");
        glUniform4f(vertexColorLocation, 0.0f, greenValue, 0.0f, 1.0f);

        // drawing code
        glBindVertexArray(VAO);
        // for rectangle
        glDrawElements(GL_TRIANGLES, 12, GL_UNSIGNED_INT, 0);

        // for triangle
        //  glDrawArrays(GL_TRIANGLES, 0, 3);

        // events
        glfwPollEvents();

        // swap front and back buffers
        glfwSwapBuffers(window);
    }

    return 0;
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}
