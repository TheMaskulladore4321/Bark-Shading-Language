#version 330

uniform mat4 mvp;
in vec3 vertexPosition;
in vec2 vertexTexCoord;
out vec2 uv;

void main() {
    gl_Position = (mvp * vec4(vertexPosition, 1.0));
    uv = vertexTexCoord;
}
