#version 450
layout(location = 0) in vec2 v_at;
layout(location = 1) flat in vec3 v_colour;
layout(location = 0) out vec4 out_colour;
void main() {
    const float r = dot(v_at, v_at);
    out_colour = vec4(v_colour * (exp(-r * 30.0) + 0.3 * exp(-r * 5.0)) * max(1.0 - r, 0.0), 1.0);
}
