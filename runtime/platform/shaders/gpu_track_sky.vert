#version 450
#extension GL_GOOGLE_include_directive : require
// The sky of a mod's track: over the whole view, as far away as depth goes.
#include "gpu_ge_draw.glsl"
layout(location = 0) out vec3 v_to;
void main() {
    const vec2 p = vec2(gl_VertexIndex == 1 ? 3.0 : -1.0, gl_VertexIndex == 2 ? 3.0 : -1.0);
    const GeDraw d = batch();
    gl_Position = vec4(p, d.vp_scale.z > 0.0 ? 1.0 : 0.0, 1.0);  // whichever way the game counts depth
    const vec2 at = ((p + 1.0) * vec2(240.0, 136.0) - (d.vp_centre.xy - d.fog.zw)) / d.vp_scale.xy;
    const vec3 ray = vec3((at.x - d.proj[2].x / d.proj[2].w) / d.proj[0].x, (at.y - d.proj[2].y / d.proj[2].w) / d.proj[1].y, 1.0 / d.proj[2].w);
    v_to = d.world[0].xyz * ray.x + d.world[1].xyz * ray.y + d.world[2].xyz * ray.z;
}
