#version 450
// Present a display framebuffer texture to the swapchain.
layout(set = 2, binding = 0) uniform sampler2D uTex;
layout(location = 0) in vec2 v_uv;
layout(location = 0) out vec4 out_color;

void main() {
    vec4 tex = texture(uTex, v_uv);
    out_color = vec4(tex.rgb, 1.0);
}
