#version 330 core
out vec4 FragColor;

uniform vec3 uColor;
uniform bool isCirclePoint;

void main() {
    if (isCirclePoint) {
    vec2 coord = gl_PointCoord * 2.0 - 1.0; 
    float dist = dot(coord, coord);         

    if (dist > 1.0)
        discard;
    }

    FragColor = vec4(uColor, 1.0);
}

