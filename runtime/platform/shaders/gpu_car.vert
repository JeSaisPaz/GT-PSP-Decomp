#version 450
#extension GL_GOOGLE_include_directive : require
// A part of a car's own model (car_model.hpp), placed as the game's car is: GeDraw::world takes the part to the camera.
// A wheel rolls around its axle, X, by texm[0].x; texm[0].y of that since the last game frame; within texm[0].z
// of its axle it is seen through.
#include "gpu_ge_draw.glsl"
layout(location = 0) in vec3 in_position;
layout(location = 1) in vec3 in_normal;
layout(location = 2) in vec4 in_tangent;
layout(location = 3) in vec2 in_uv;
layout(location = 0) out vec3 v_place;   // from the camera, metres
layout(location = 1) out vec3 v_normal;
layout(location = 2) out vec4 v_tangent;
layout(location = 3) out vec2 v_uv;
layout(location = 4) out float v_fog;
layout(location = 5) out vec4 v_own;     // the tangent as it is in the file
layout(location = 6) out float v_from_axle;
out gl_PerVertex { vec4 gl_Position; float gl_ClipDistance[1]; };

void main() {
    const GeDraw d = batch();
    const vec4 roll = draws[draw_index].texm[0];
    const float angle = roll.x - (between != 0u ? roll.y * (1.0 - time.x) : 0.0), c = cos(angle), s = sin(angle);
    const mat3 rolled = mat3(1.0, 0.0, 0.0, 0.0, c, s, 0.0, -s, c);
    const mat3 turned = transpose(mat3(d.world[0].xyz, d.world[1].xyz, d.world[2].xyz)) * rolled;
    const vec4 world = vec4(turned * in_position + vec3(d.world[0].w, d.world[1].w, d.world[2].w), 1.0);
    const vec3 view = vec3(dot(d.view[0], world), dot(d.view[1], world), dot(d.view[2], world));
    const vec4 clip = d.proj[0] * view.x + d.proj[1] * view.y + d.proj[2] * view.z + d.proj[3];
    v_place = world.xyz;
    v_normal = turned * in_normal;
    v_tangent = vec4(turned * in_tangent.xyz, in_tangent.w);
    v_own = in_tangent;
    v_from_axle = length(in_position.yz);
    v_uv = in_uv;
    v_fog = (d.vertex.w & kVertexFog) != 0u ? clamp((view.z + d.fog.x) * d.fog.y, 0.0, 1.0) : 1.0;
    // As gpu_ge.vert places what the game draws.
    gl_Position = vec4((clip.xyz * d.vp_scale.xyz + (d.vp_centre.xyz - vec3(d.fog.zw, 0.0)) * clip.w) / vec3(240.0, 136.0, 65535.0), clip.w);
    gl_Position.xy -= clip.w;
    gl_ClipDistance[0] = clip.z + clip.w;
}
