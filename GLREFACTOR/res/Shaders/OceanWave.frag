#version 450 core
out vec4 FragColor;

in vec3 colPos;

void main() {
    FragColor = vec4(colPos, 1);
}