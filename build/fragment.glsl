#version 330

uniform mat4 mvp;
in vec2 uv;
out vec4 fragColor;

void main() {
    fragColor = vec4(uv.x, uv.y, 0.35, 1.0);
}
