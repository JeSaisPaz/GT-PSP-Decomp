// What one batch draws with, shared by the vertex and fragment shaders: struct GeDraw in gpu_ge.cpp.
struct Light {
    vec4 vec;   // w: type (0 directional, 1 point, 2 spot)
    vec4 att;   // w: component (0 ambient and diffuse, 1 also specular, 2 powered diffuse)
    vec4 spot;  // w: cutoff
    vec4 amb;   // w: spot exponent
    vec4 dif;   // w: 1 when enabled
    vec4 spec;
};
struct GeDraw {
    vec4 world[3], view[3];  // rows, translation in w
    vec4 proj[4];            // columns
    vec4 texm[3];            // rows
    vec4 vp_scale;           // w: 1 to snap to the GE's 1/16 pixel
    vec4 vp_centre;
    vec4 uv;                 // scale, offset
    vec4 fog;                // end, slope; drawing offset in pixels
    uvec4 vertex;            // first byte, stride, vertex type, flags (kVertex...)
    uvec4 offset;            // of texture coordinate, colour, normal, position
    vec4 material;           // colour of vertices without one
    vec4 emissive, mat_amb, mat_dif, mat_spec, ambient;  // mat_spec.w: specular exponent
    Light light[4];
    uvec4 flags;             // fragment flags (kFrag...), output alpha, source factor, depth range min | max << 16
    uvec4 colour;            // fog, texture environment, fixed source factor, alpha test ref | mask << 8
    uvec4 tex;               // width, height, highest level | first odd level << 8, filter register
    ivec4 lod;               // slope as GELog16
    uvec4 dither;            // one matrix row each, 4 bits per entry
    uvec4 colour_test;       // reference, mask; log2 of the odd levels' sizes, 4 bits each, width first; of a
                             // drawing: the share of the texture it covers, two floats
    vec4 track[3];           // of a car with kVertexShade: rows, camera to the mod's track it is on
                             // A car of the game under modern light has in texm[1] its up, in texm[2] how much it reflects.
};
layout(std430, set = 0, binding = 0) readonly buffer Draws { GeDraw draws[]; };
layout(push_constant) uniform Push { uint draw_index; uint scale; uint anisotropy; uint between; uint upscale; uint material; };  // upscale: GpuGe::Options; material: gpu_car.frag, or kCarTwoSided... of gpu_ge.frag

// Pictures between two game frames: where each batch was in the frame before, and how far the time has got from there.
struct Pose {  // gpu_ge_motion.hpp
    vec4 world[3], view[3];
    vec4 proj[4];
    vec4 texm[3];
    vec4 uv;
};
layout(std430, set = 0, binding = 2) readonly buffer Between { vec4 time; Pose poses[]; };
GeDraw batch() {
    GeDraw d = draws[draw_index];
    if (between == 0u) return d;
    const Pose from = poses[draw_index];
    for (int i = 0; i < 3; ++i) {
        d.world[i] = mix(from.world[i], d.world[i], time.x);
        d.view[i] = mix(from.view[i], d.view[i], time.x);
        d.texm[i] = mix(from.texm[i], d.texm[i], time.x);
    }
    for (int i = 0; i < 4; ++i) d.proj[i] = mix(from.proj[i], d.proj[i], time.x);
    d.uv = mix(from.uv, d.uv, time.x);
    return d;
}

const uint kVertexLighting = 1u, kVertexReverseNormal = 2u, kVertexFog = 4u, kVertexNoDepthClamp = 1u << 15, kVertexShade = 1u << 16;  // texgen mode << 4, source << 6,
                                                                               // shade lights << 8, << 10, material update << 12
const uint kFragTexture = 1u, kFragTexAlpha = 2u, kFragDouble = 4u, kFragFog = 8u, kFragClear = 16u, kFragQuantise = 32u,
           kFragDither = 64u, kFragAlphaTest = 128u, kFragWrapU = 256u, kFragWrapV = 512u, kFragColourTest = 1024u,
           kFragFlat = 2048u,
           kFragHd = 32768u, kFragDrawing = 1u << 26;  // texture function << 12, alpha test << 16, colour test << 20, framebuffer format << 24

// How much of the sun the scenery of a mod's track leaves to a car's place, given as the camera sees it: gpu_track.cpp draws
// the pictures. For draws with kVertexShade.
layout(set = 0, binding = 3) uniform sampler2DArrayShadow shade_pictures;
layout(std430, set = 0, binding = 4) readonly buffer ShadeFrame { mat4 to_picture[3]; vec4 texel; } shade_frame;
float sun_left(const GeDraw d, vec3 place, vec3 normal) {
    const vec4 p = vec4(place, 1.0);
    const vec3 at = vec3(dot(d.track[0], p), dot(d.track[1], p), dot(d.track[2], p)), out_of = vec3(dot(d.track[0].xyz, normal), dot(d.track[1].xyz, normal), dot(d.track[2].xyz, normal));
    for (int i = 0; i < 3; ++i) {
        const vec3 q = (shade_frame.to_picture[i] * vec4(at + out_of * (shade_frame.texel[i] * 1.6 + 0.05), 1.0)).xyz;
        if (max(abs(q.x), abs(q.y)) > 0.985) continue;
        const float texel = 1.0 / float(textureSize(shade_pictures, 0).x);
        float sum = 0.0;
        for (int k = 0; k < 9; ++k) sum += textureGrad(shade_pictures, vec4(q.xy * 0.5 + 0.5 + texel * 1.5 * (vec2(k % 3, k / 3) - 1.0), float(i), q.z), vec2(0.0), vec2(0.0));
        return sum / 9.0;
    }
    return 1.0;
}
