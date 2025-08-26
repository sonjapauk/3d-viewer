#version 330 core

in float fragAlongLine;
out vec4 FragColor;

uniform vec3 uColor;
uniform float dashSize;
uniform float gapSize;

void main() {
    float total = dashSize + gapSize;
    float patternPos = mod(fragAlongLine, total);

    if (patternPos > dashSize) {
        discard;
    }

    FragColor = vec4(uColor, 1.0);
}
