#version 460 core
out vec4 FragColor;

uniform vec4 ourColor; // input variable from vertex_shader

void main()
{
    FragColor = ourColor;
}