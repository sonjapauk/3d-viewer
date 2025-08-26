#version 330 core

layout(lines) in;
layout(triangle_strip, max_vertices = 4) out;

uniform vec2 viewport;
uniform float thickness;

out float fragAlongLine;

void main() {
    vec4 p0 = gl_in[0].gl_Position;
    vec4 p1 = gl_in[1].gl_Position;

    vec2 ndc0 = p0.xy / p0.w;
    vec2 ndc1 = p1.xy / p1.w;

    vec2 dir = normalize(ndc1 - ndc0);
    vec2 normal = vec2(-dir.y, dir.x);

    float aspect = viewport.x / viewport.y;
    vec2 offset = normal * thickness / viewport.y;
    offset.x *= aspect;

    float lineLength = length(ndc1 - ndc0);

    gl_Position = vec4((ndc0 + offset) * p0.w, p0.z, p0.w);
    fragAlongLine = 0.0;
    EmitVertex();

    gl_Position = vec4((ndc0 - offset) * p0.w, p0.z, p0.w);
    fragAlongLine = 0.0;
    EmitVertex();

    gl_Position = vec4((ndc1 + offset) * p1.w, p1.z, p1.w);
    fragAlongLine = lineLength;
    EmitVertex();

    gl_Position = vec4((ndc1 - offset) * p1.w, p1.z, p1.w);
    fragAlongLine = lineLength;
    EmitVertex();

    EndPrimitive();
}

