#version 450
#extension GL_GOOGLE_include_directive : require
// The lamps of a car of the game at night: its model has none that shine, so each gets a glow, which hides that the place
// is reckoned from the wheels. `world` is the car's; track[0]: half the track, front and rear axle, how far they are on;
// track[1].x: 1 while it brakes.
#include "gpu_ge_draw.glsl"
layout(location = 0) out vec2 v_at;
layout(location = 1) flat out vec3 v_colour;
void main() {
    const GeDraw d = batch();
    const int lamp = gl_VertexIndex / 6, corner = gl_VertexIndex % 6;
    const bool front = lamp < 2;
    const vec3 place = vec3((lamp % 2 == 0 ? 0.8 : -0.8) * d.track[0].x, front ? 0.62 : 0.74, front ? d.track[0].y + 0.6 : d.track[0].z - 0.65);
    vec3 p = vec3(dot(d.world[0], vec4(place, 1.0)), dot(d.world[1], vec4(place, 1.0)), dot(d.world[2], vec4(place, 1.0)));
    const float far = length(p), ahead = front ? 1.0 : -1.0;
    const float facing = dot(vec3(d.world[0].z, d.world[1].z, d.world[2].z) * ahead, -p / far);
    v_at = vec2(corner == 1 || corner == 2 || corner == 4 ? 1.0 : -1.0, corner >= 2 && corner != 3 ? 1.0 : -1.0);
    v_colour = (front ? vec3(1.0, 0.94, 0.82) * (0.45 + 0.75 * max(facing, 0.0)) : vec3(1.0, 0.05, 0.03) * (0.5 + 0.7 * d.track[1].x)) * smoothstep(0.02, 0.4, facing) * d.track[0].w;
    p *= max(1.0 - 0.3 / far, 0.2);  // out of the body it may lie in
    p.xy += v_at * max(front ? 0.42 : 0.3, far * 0.006);
    if (d.fog.y != 0.0) v_colour *= clamp((p.z + d.fog.x) * d.fog.y, 0.0, 1.0);
    const vec4 clip = d.proj[0] * p.x + d.proj[1] * p.y + d.proj[2] * p.z + d.proj[3];
    gl_Position = vec4((clip.xyz * d.vp_scale.xyz + (d.vp_centre.xyz - vec3(d.fog.zw, 0.0)) * clip.w) / vec3(240.0, 136.0, 65535.0), clip.w);
    gl_Position.xy -= clip.w;
}
