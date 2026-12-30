// What the shaders of a mod's track share: gpu_track.cpp has the same records. All light is linear and as bright as it is
// shown: 1 is what a white wall may show before it is held back.
struct TrackPlaced { vec4 rows[3]; vec4 tint; };
struct TrackMaterial { vec4 tint; float metal, bump, glow, specular; uint flags, unused0, unused1, unused2; };  // tint.w: roughness
struct TrackLamp { vec4 at, direction, colour; mat4 shadow; };  // TrackLamp of track_model.hpp
struct TrackCar { vec4 rows[3]; vec4 lights; };                 // car to track; lights.x: how far its head lights are on
layout(std430, set = 1, binding = 0) readonly buffer TrackFrame {
    mat4 sun_shadow[3];
    vec4 sun_texel;    // metres of a texel of each of its pictures
    vec4 sun;          // direction to it
    vec4 sun_colour;   // w: 0 without a sun
    vec4 around[9];
    vec4 grid;         // of the lamps: x, z, 1 / side of a square; w: lamp pictures side by side in theirs
    uvec4 size;        // squares across, down; cars
    vec4 sky;          // what its picture is multiplied by to be shown, to be mirrored; how far it is turned, 0 to 1
    TrackCar cars[16];
} frame;
layout(std430, set = 1, binding = 1) readonly buffer Materials { TrackMaterial materials[]; };
layout(std430, set = 1, binding = 2) readonly buffer Lamps { TrackLamp lamps[]; };
layout(std430, set = 1, binding = 3) readonly buffer Cells { uint cells[]; };  // first and count of each square; the lamps' numbers
layout(std430, set = 1, binding = 4) readonly buffer Placed { TrackPlaced placed[]; };
layout(std430, set = 1, binding = 5) readonly buffer Seen { uint seen[]; };    // by gl_InstanceIndex: which of `placed`
layout(set = 1, binding = 6) uniform sampler2D sky_picture;
layout(set = 1, binding = 7) uniform sampler2D mirrored_sky;    // smaller, without the sun, rougher the smaller it is
layout(set = 1, binding = 8) uniform sampler2DArrayShadow sun_depth;
layout(set = 1, binding = 9) uniform sampler2DShadow lamp_depth;

const uint kTwoSided = 2u, kLeaf = 4u, kGlowByColour = 8u;  // gt::track::Material::flags

vec2 sky_at(vec3 to) { return vec2(atan(to.x, to.z) / 6.2831853 + 0.5 - frame.sky.z, acos(clamp(to.y, -1.0, 1.0)) / 3.1415927); }

// As it is up to about half of white, then ever slower: under a lamp the ground keeps its pattern.
vec3 shown(vec3 c) {
    const float kEven = 0.55;
    const vec3 over = max(c - kEven, 0.0) / (1.0 - kEven);
    c = min(c, kEven) + (1.0 - kEven) * over / (1.0 + over);
    return pow(max(c, 0.0), vec3(1.0 / 2.2));
}
