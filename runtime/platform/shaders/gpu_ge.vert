#version 450
#extension GL_GOOGLE_include_directive : require
// GE vertex processing (runtime/ge/vertex.cpp) on the raw vertices of a display list. With READY the
// vertices come transformed from the CPU: sprites, lines, and skinned or morphed meshes. With CAR they are lit in gpu_ge.frag.
#include "gpu_ge_draw.glsl"
#ifdef READY
layout(location = 0) in vec4 in_pos;     // homogeneous, 480x272 screen
layout(location = 1) in vec4 in_colour;
layout(location = 2) in vec4 in_uvf;     // u, v, fog, distance to the near plane
layout(location = 3) in uint in_level;   // TEXLEVEL mode | bias << 2
layout(location = 4) in vec4 in_part;
#else
layout(std430, set = 0, binding = 1) readonly buffer Vertices { uint words[]; };
#endif
layout(location = 0) out vec4 v_colour;
layout(location = 1) flat out vec4 v_flat;
layout(location = 2) out vec4 v_uvqf;
layout(location = 3) flat out ivec2 v_level;
layout(location = 4) flat out vec4 v_part;  // of the texture a 2D image shows: first and last u, v; empty in 3D
#ifdef CAR
layout(location = 5) out vec3 v_place;   // from the camera, metres
layout(location = 6) out vec3 v_normal;  // 0 where the mesh has none
layout(location = 7) out vec2 v_shine;   // how much is mirrored, 1 all of it; the second 1 where anything is
#endif
out gl_PerVertex { vec4 gl_Position; float gl_PointSize; float gl_ClipDistance[1]; };

ivec2 level_of(uint v) { return ivec2(v & 3u, int(v << 22) >> 24); }
void place(vec4 p, float near) {
    gl_Position = p;
    gl_PointSize = float(scale);
    gl_ClipDistance[0] = near;
}

#ifdef READY
void main() {
    v_colour = v_flat = in_colour;
    v_uvqf = vec4(in_uvf.xy, 1.0, in_uvf.z);
    v_level = level_of(in_level);
    v_part = in_part;
    place(in_pos, in_uvf.w);
}
#else
uint byte_at(uint a) { return words[a >> 2] >> ((a & 3u) * 8u) & 255u; }
uint half_at(uint a) { return words[a >> 2] >> ((a & 2u) * 8u) & 65535u; }
float s8(uint v) { return float(int(v << 24) >> 24) / 128.0; }
float s16(uint v) { return float(int(v << 16) >> 16) / 32768.0; }

vec3 vector_at(uint a, uint format) {
    if (format == 1u) return vec3(s8(byte_at(a)), s8(byte_at(a + 1u)), s8(byte_at(a + 2u)));
    if (format == 2u) return vec3(s16(half_at(a)), s16(half_at(a + 2u)), s16(half_at(a + 4u)));
    return vec3(uintBitsToFloat(words[a >> 2]), uintBitsToFloat(words[(a >> 2) + 1u]), uintBitsToFloat(words[(a >> 2) + 2u]));
}
vec2 uv_at(uint a, uint format) {
    if (format == 1u) return vec2(byte_at(a), byte_at(a + 1u)) / 128.0;
    if (format == 2u) return vec2(half_at(a), half_at(a + 2u)) / 32768.0;
    if (format == 3u) return vec2(uintBitsToFloat(words[a >> 2]), uintBitsToFloat(words[(a >> 2) + 1u]));
    return vec2(0.0);
}
vec4 colour_at(uint a, uint format) {
    if (format == 7u) return unpackUnorm4x8(words[a >> 2]);
    const uint c = half_at(a);
    if (format == 4u) return vec4(vec3(c & 31u, c >> 5 & 63u, c >> 11) / vec3(31.0, 63.0, 31.0), 1.0);
    if (format == 5u) return vec4(vec3(c & 31u, c >> 5 & 31u, c >> 10 & 31u) / 31.0, float(c >> 15));
    return vec4(c & 15u, c >> 4 & 15u, c >> 8 & 15u, c >> 12) / 15.0;
}

vec3 unit(vec3 v) {
    const float l = dot(v, v);
    return l > 1e-30 ? v / sqrt(l) : vec3(0.0, 0.0, 1.0);
}
float ge_pow(float v, float e) { return e <= 0.0 ? 1.0 : v > 0.0 ? pow(v, e) : v; }

vec4 lit(const GeDraw d, vec4 vertex, vec3 pos, vec3 normal) {
    const uint update = d.vertex.w >> 12;
    const vec4 amb = (update & 1u) != 0u ? vertex : d.mat_amb;
    const vec3 dif = (update & 2u) != 0u ? vertex.rgb : d.mat_dif.rgb, spec = (update & 4u) != 0u ? vertex.rgb : d.mat_spec.rgb;
    vec3 c = d.emissive.rgb + amb.rgb * d.ambient.rgb;
    const float sun = (d.vertex.w & kVertexShade) != 0u ? sun_left(d, pos, normal) : 1.0;  // the first light is it
    for (int i = 0; i < 4; ++i) {
        Light l = d.light[i];
        if (l.dif.w == 0.0) continue;
        if (i == 0) l.dif.rgb *= sun, l.spec.rgb *= sun;
        vec3 to = l.vec.xyz;
        float att = 1.0;
        if (l.vec.w != 0.0) {
            to -= pos;
            const float dist = length(to), den = dot(l.att.xyz, vec3(1.0, dist, dist * dist));
            to = unit(to);
            att = den > 0.0 ? clamp(1.0 / den, 0.0, 1.0) : 0.0;
        }
        if (l.vec.w >= 2.0) {
            const float s = dot(l.spot.xyz, to);
            att *= s >= l.spot.w ? max(0.0, ge_pow(s, l.amb.w)) : 0.0;
        }
        c += l.amb.rgb * amb.rgb * att;
        float f = dot(to, normal);
        if (l.att.w == 2.0) f = ge_pow(f, d.mat_spec.w);
        if (f > 0.0) c += l.dif.rgb * dif * (att * f);
        if (l.att.w == 1.0 && f >= 0.0) {
            const float s = ge_pow(dot(unit(to + vec3(0.0, 0.0, 1.0)), normal), d.mat_spec.w);
            if (s > 0.0) c += l.spec.rgb * spec * (att * s);
        }
    }
    return vec4(c, amb.a * d.ambient.a);
}

// The GE's floats have 16 bits of mantissa and its viewport arithmetic truncates (ge/gemath.hpp). Screen positions
// near 2048 then move in steps of 1/32 pixel, which decides whether neighbouring meshes meet without a gap.
float f24(float f) { return uintBitsToFloat(floatBitsToUint(f) & 0xFFFFFF00u); }
float ge_add(float a, float b) {
    const float big = abs(a) >= abs(b) ? a : b, small = abs(a) >= abs(b) ? b : a;
    const float step = uintBitsToFloat(floatBitsToUint(big) & 0x7F800000u) / 32768.0;
    return step == 0.0 ? 0.0 : f24(big + trunc(small / step) * step);
}
vec3 ge_screen(vec4 clip, const GeDraw d) {
    precise const float inverse = uintBitsToFloat(floatBitsToUint(1.0 / f24(clip.w)) & 0xFFFFFF80u);
    vec3 s;
    for (int i = 0; i < 3; ++i) {
        precise const float ndc = f24(f24(clip[i]) * inverse);
        s[i] = ge_add(f24(ndc * d.vp_scale[i]), d.vp_centre[i]);
    }
    return vec3(floor(s.xy * 16.0) / 16.0 - d.fog.zw, floor(s.z));
}

void main() {
    const GeDraw d = batch();
    // The game changes the level bias between almost any two draws: it is in the index, above the vertex number.
    const uint number = uint(gl_VertexIndex);
    v_level = level_of(number >> 22);
    v_part = vec4(0.0);
    const uint at = d.vertex.x + (number & 0x3FFFFFu) * d.vertex.y, type = d.vertex.z, flags = d.vertex.w;
    const vec4 model = vec4(vector_at(at + d.offset.w, type >> 7 & 3u), 1.0);
    const vec2 uv = uv_at(at + d.offset.x, type & 3u);
    const uint colour = type >> 2 & 7u, normal_type = type >> 5 & 3u;
    vec4 c = colour >= 4u ? colour_at(at + d.offset.y, colour) : d.material;
    const vec3 n = normal_type != 0u ? vector_at(at + d.offset.z, normal_type) : vec3(0.0, 0.0, 1.0);

    const vec4 world = vec4(dot(d.world[0], model), dot(d.world[1], model), dot(d.world[2], model), 1.0);
    vec3 wn = vec3(dot(d.world[0].xyz, n), dot(d.world[1].xyz, n), dot(d.world[2].xyz, n));
    wn = unit((flags & kVertexReverseNormal) != 0u ? -wn : wn);
#ifdef CAR
    v_place = world.xyz;
    v_normal = normal_type != 0u ? wn : vec3(0.0);
    const uint shine = byte_at(at + d.vertex.y - 4u);  // copy_strip() of gpu_ge.cpp
    v_shine = vec2(float(shine) / 128.0, shine != 0u ? 1.0 : 0.0);
    // What its material takes of the light. Tyres have little but the ambient light; what is not lit has its light painted
    // in, and the texture doubles it.
    if ((flags & kVertexLighting) != 0u) {
        const uint update = d.vertex.w >> 12 & 7u;
        const vec4 amb = (update & 1u) != 0u ? c : d.mat_amb;
        c = vec4(0.5 * (amb.rgb + ((update & 2u) != 0u ? c.rgb : d.mat_dif.rgb)), amb.a * d.ambient.a);
    } else if ((d.flags.x & kFragDouble) != 0u) {
        c.rgb *= 2.0;
    }
#else
    if ((flags & kVertexLighting) != 0u) c = lit(d, c, world.xyz, wn);
#endif
    v_colour = v_flat = floor(clamp(c, 0.0, 1.0) * 255.0 + 0.5) / 255.0;

    const vec3 view = vec3(dot(d.view[0], world), dot(d.view[1], world), dot(d.view[2], world));
    const vec4 clip = d.proj[0] * view.x + d.proj[1] * view.y + d.proj[2] * view.z + d.proj[3];
    const float fog = (flags & kVertexFog) != 0u ? clamp((view.z + d.fog.x) * d.fog.y, 0.0, 1.0) : 1.0;

    const uint texgen = flags >> 4 & 3u, source = flags >> 6 & 3u;
    vec3 uvq = vec3(uv * d.uv.xy + d.uv.zw, 1.0);
    if (texgen == 1u) {
        const vec4 s = vec4(source == 0u ? model.xyz : source == 1u ? vec3(uv, 0.0) : source == 2u ? unit(n) : n, 1.0);
        uvq = vec3(dot(d.texm[0], s), dot(d.texm[1], s), dot(d.texm[2], s));
    } else if (texgen == 2u) {
        uvq.xy = (vec2(dot(unit(d.light[flags >> 8 & 3u].vec.xyz), wn), dot(unit(d.light[flags >> 10 & 3u].vec.xyz), wn)) + 1.0) * 0.5;
    }
    v_uvqf = vec4(uvq, fog);
    const vec3 half_screen = vec3(240.0, 136.0, 65535.0);
    vec4 p = vec4((clip.xyz * d.vp_scale.xyz + (d.vp_centre.xyz - vec3(d.fog.zw, 0.0)) * clip.w) / half_screen, clip.w);
    if (d.vp_scale.w != 0.0 && clip.z + clip.w >= 0.0 && clip.w > 0.0) p.xyz = ge_screen(clip, d) / half_screen * clip.w;
    p.xy -= clip.w;
    // The GE has no room for positions outside 4096x4096, and without depth clamping none for depths outside 16 bits: it
    // leaves out triangles with such a corner. A position that is not a number does the same here.
    const vec3 at_screen = clip.xyz / clip.w * d.vp_scale.xyz + d.vp_centre.xyz;
    const bool visible = clip.z + clip.w >= 0.0;
    const bool no_clamp = (d.vertex.w & kVertexNoDepthClamp) != 0u;
    if (((visible || no_clamp) && any(greaterThan(abs(at_screen.xy - 2048.0), vec2(2048.0)))) ||
        (no_clamp && (clip.w <= 0.0 || at_screen.z < 0.0 || at_screen.z >= 65536.0)))
        p = vec4(uintBitsToFloat(0x7FC00000u));
    place(p, clip.z + clip.w);
}
#endif
