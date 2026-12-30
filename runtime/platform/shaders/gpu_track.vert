#version 450
#extension GL_GOOGLE_include_directive : require
// A model of a mod's track where it stands. With SHADOW as the sun or a lamp sees it, for their shadow pictures.
#include "gpu_ge_draw.glsl"
#include "gpu_track.glsl"
layout(location = 0) in vec3 in_position;
layout(location = 1) in vec4 in_normal;
layout(location = 2) in vec4 in_tangent;
layout(location = 3) in vec2 in_uv;
layout(location = 4) in vec4 in_colour;
layout(location = 0) out vec3 v_place;   // in the track
layout(location = 1) out vec3 v_normal;
layout(location = 2) out vec4 v_tangent;
layout(location = 3) out vec2 v_uv;
layout(location = 4) out vec4 v_colour;
layout(location = 5) out float v_fog;
layout(location = 6) flat out vec3 v_eye;
out gl_PerVertex { vec4 gl_Position; float gl_ClipDistance[1]; };
invariant gl_Position;  // drawn twice, first for the depth alone: both must come out alike

void main() {
    const TrackPlaced p = placed[seen[gl_InstanceIndex]];
    const vec4 model = vec4(in_position, 1.0);
    const vec4 place = vec4(dot(p.rows[0], model), dot(p.rows[1], model), dot(p.rows[2], model), 1.0);
    v_uv = in_uv;
#ifdef SHADOW
    gl_Position = (draw_index < 3u ? frame.sun_shadow[draw_index] : lamps[draw_index - 3u].shadow) * place;
    gl_ClipDistance[0] = 1.0;
#else
    const GeDraw d = batch();
    const vec4 world = vec4(dot(d.world[0], place), dot(d.world[1], place), dot(d.world[2], place), 1.0);
    const vec3 view = vec3(dot(d.view[0], world), dot(d.view[1], world), dot(d.view[2], world));
    const vec4 clip = d.proj[0] * view.x + d.proj[1] * view.y + d.proj[2] * view.z + d.proj[3];
    const vec3 gone = vec3(d.world[0].w, d.world[1].w, d.world[2].w);  // the game has its camera in here
    v_eye = -(d.world[0].xyz * gone.x + d.world[1].xyz * gone.y + d.world[2].xyz * gone.z);
    v_place = place.xyz;
    // Right for things that are stretched too: the rows of the inverse, turned round.
    const vec3 r0 = p.rows[0].xyz, r1 = p.rows[1].xyz, r2 = p.rows[2].xyz;
    v_normal = vec3(dot(cross(r1, r2), in_normal.xyz), dot(cross(r2, r0), in_normal.xyz), dot(cross(r0, r1), in_normal.xyz));
    v_tangent = vec4(dot(r0, in_tangent.xyz), dot(r1, in_tangent.xyz), dot(r2, in_tangent.xyz), in_tangent.w);
    v_colour = vec4(in_colour.rgb * p.tint.rgb, 1.0);
    v_fog = d.fog.y != 0.0 ? clamp((view.z + d.fog.x) * d.fog.y, 0.0, 1.0) : 1.0;
    // As gpu_ge.vert places what the game draws.
    gl_Position = vec4((clip.xyz * d.vp_scale.xyz + (d.vp_centre.xyz - vec3(d.fog.zw, 0.0)) * clip.w) / vec3(240.0, 136.0, 65535.0), clip.w);
    gl_Position.xy -= clip.w;
    gl_ClipDistance[0] = clip.z + clip.w;
#endif
}
