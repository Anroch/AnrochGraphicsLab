#version 460 core
out vec4 FragColor;

in vec4 vertexColor; // input variable from vertex_shader

void main()
{
    FragColor = vertexColor;
}