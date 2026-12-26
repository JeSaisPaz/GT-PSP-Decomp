#version 450
// GE vertex: GeEngine emits clip-space vertices; no transform here. The GE
// convention matches Vulkan: NDC x right [-1,1], y down [-1,1], z [0,1].
layout(location = 0) in vec4 in_pos;
layout(location = 1) in vec4 in_color;
layout(location = 2) in vec3 in_uvq;
layout(location = 3) in float in_fog;

layout(location = 0) out vec4 v_color;
layout(location = 1) out vec3 v_uvq;
layout(location = 2) out float v_fog;

void main() {
    gl_Position = in_pos;
    gl_PointSize = 1.0;
    v_color = in_color;
    v_uvq = in_uvq;
    v_fog = in_fog;
}
