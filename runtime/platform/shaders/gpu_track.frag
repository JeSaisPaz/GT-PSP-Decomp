#version 450
#extension GL_GOOGLE_include_directive : require
// A mod's track in the light of its time of day: sky, sun, lamps, the cars' head lights, the game's fog. Drawn twice: first
// kDepth, where cut-out things lose their holes, then colours only where that depth is; so no point is lit twice.
// With SHADOW: the holes in a shadow picture.
#include "gpu_ge_draw.glsl"
#include "gpu_track.glsl"
layout(location = 0) in vec3 v_place;
layout(location = 1) in vec3 v_normal;
layout(location = 2) in vec4 v_tangent;
layout(location = 3) in vec2 v_uv;
layout(location = 4) in vec4 v_colour;
layout(location = 5) in float v_fog;
layout(location = 6) flat in vec3 v_eye;
layout(set = 2, binding = 0) uniform sampler2D colour_picture;
layout(set = 2, binding = 1) uniform sampler2D normal_picture;
layout(set = 2, binding = 2) uniform sampler2D surface_picture;  // roughness, light from everywhere
layout(set = 2, binding = 3) uniform sampler2D glow_picture;
// PipelineKey of gpu_track.cpp.
layout(constant_id = 0) const uint kDepth = 0u;
layout(constant_id = 1) const uint kFull = 1u;   // TrackDetail
layout(constant_id = 2) const uint kSun = 1u;
layout(constant_id = 3) const uint kLamps = 1u;

#ifdef SHADOW
void main() { if (texture(colour_picture, v_uv).a < 0.4) discard; }
#else
layout(location = 0) out vec4 out_colour;

bool hole(uint flags) {
    float a = texture(colour_picture, v_uv).a;
    // In a picture's smaller sizes a leaf thins out: that is made up for.
    const vec2 size = vec2(textureSize(colour_picture, 0)), x = dFdx(v_uv) * size, y = dFdy(v_uv) * size;
    a *= 1.0 + max(0.0, 0.5 * log2(max(dot(x, x), dot(y, y)))) * 0.28;
    // A card of leaves or grass seen along its face is a line, not a leaf: from above, grass would be specks.
    if ((flags & kLeaf) != 0u) {
        const vec3 face = cross(dFdx(v_place), dFdy(v_place));
        a *= smoothstep(0.08, 0.35, abs(dot(face, normalize(v_eye - v_place))) / max(length(face), 1e-12));
    }
    return a < 0.45;
}

vec3 light_around(vec3 n) {
    return max(frame.around[0].rgb + frame.around[1].rgb * n.y + frame.around[2].rgb * n.z + frame.around[3].rgb * n.x + frame.around[4].rgb * (n.x * n.y) +
               frame.around[5].rgb * (n.y * n.z) + frame.around[6].rgb * (3.0 * n.z * n.z - 1.0) + frame.around[7].rgb * (n.x * n.z) +
               frame.around[8].rgb * (n.x * n.x - n.y * n.y), vec3(0.0));
}

float sun_seen(vec3 normal) {
    for (int i = 0; i < 3; ++i) {
        const vec3 q = (frame.sun_shadow[i] * vec4(v_place + normal * frame.sun_texel[i] * 1.6, 1.0)).xyz;
        if (max(abs(q.x), abs(q.y)) > 0.985) continue;
        const vec2 at = q.xy * 0.5 + 0.5, texel = 1.0 / vec2(textureSize(sun_depth, 0).xy);
        float sum = 0.0;
        for (int k = 0; k < 4; ++k) sum += texture(sun_depth, vec4(at + texel * (vec2(k & 1, k >> 1) * 1.6 - 0.8), float(i), q.z));
        return sum * 0.25;
    }
    return 1.0;
}

float lamp_seen(uint number, vec3 normal) {
    const vec4 q = lamps[number].shadow * vec4(v_place + normal * 0.12, 1.0);
    const float across = frame.grid.w, texel = 1.0 / float(textureSize(lamp_depth, 0).x);
    const vec2 tile = vec2(number % uint(across), number / uint(across)), at = q.xy / q.w * 0.5 + 0.5;
    if (q.w <= 0.0 || any(greaterThan(abs(at - 0.5), vec2(0.5)))) return 1.0;  // wider than its picture
    const vec2 low = (tile / across) + texel * 1.5, high = ((tile + 1.0) / across) - texel * 1.5;
    float sum = 0.0;
    for (int k = 0; k < 4; ++k) sum += texture(lamp_depth, vec3(clamp((tile + at) / across + (vec2(k & 1, k >> 1) - 0.5) * 1.6 * texel, low, high), q.z / q.w));
    return sum * 0.25;
}

// What the cars leave of a lamp: each is a box with soft edges, as dark as the ray's way through it is long.
float past_cars(vec3 lamp) {
    float left = 1.0;
    for (uint i = 0u; i < frame.size.z; ++i) {
        const TrackCar car = frame.cars[i];
        const vec3 away = v_place - vec3(car.rows[0].w, car.rows[1].w, car.rows[2].w);
        if (dot(away, away) > 64.0) continue;
        const mat3 to_car = mat3(car.rows[0].xyz, car.rows[1].xyz, car.rows[2].xyz);
        const vec3 p = to_car * away - vec3(0.0, 0.62, 0.0), ray = normalize(to_car * (lamp - v_place)) + 1e-5;
        const vec3 size = vec3(0.86, 0.5, 2.1), a = (-size - p) / ray, b = (size - p) / ray, low = min(a, b), high = max(a, b);
        left *= 1.0 - 0.92 * smoothstep(0.0, 0.8, min(high.x, min(high.y, high.z)) - max(max(low.x, max(low.y, low.z)), 0.0));
    }
    return left;
}

// Of a surface that is rough in the small: how much light it throws from `to` to the eye, times the cosine.
float highlight(vec3 normal, vec3 to, vec3 to_eye, float roughness) {
    const float a = roughness * roughness, a2 = a * a;
    const float lit = max(dot(normal, to), 0.0), towards = max(dot(normal, to_eye), 0.02), half_way = max(dot(normal, normalize(to + to_eye)), 0.0);
    const float k = half_way * half_way * (a2 - 1.0) + 1.0;
    // Its bumps stand in each other's way: without that, ground seen flat against the light would turn white.
    const float hidden = 0.5 / (lit * sqrt(towards * towards * (1.0 - a2) + a2) + towards * sqrt(lit * lit * (1.0 - a2) + a2) + 1e-5);
    return min(a2 / (k * k) * hidden * lit, 30.0);
}
vec3 fresnel(vec3 straight, float towards) { return straight + (1.0 - straight) * pow(1.0 - towards, 5.0); }

void main() {
    const TrackMaterial m = materials[material];
    if (kDepth != 0u) {
        if (hole(m.flags)) discard;
        out_colour = vec4(0.0);
        return;
    }
    const vec3 to_place = v_place - v_eye;
    const float far = length(to_place);
    const vec3 to_eye = -to_place / far;
    const bool leaf = (m.flags & kLeaf) != 0u;
    vec3 normal = normalize(v_normal);
    if (!leaf && (m.flags & kTwoSided) != 0u && dot(normal, to_eye) < 0.0) normal = -normal;
    const vec3 face = normal;
    if (kFull != 0u && m.bump > 0.0) {
        const vec2 tilt = (texture(normal_picture, v_uv).xy * 2.0 - 1.0) * m.bump;
        const vec3 along = normalize(v_tangent.xyz - normal * dot(normal, v_tangent.xyz) + 1e-6), up = cross(normal, along) * (v_tangent.w < 0.0 ? -1.0 : 1.0);
        normal = normalize(along * tilt.x + up * tilt.y + normal * sqrt(max(1.0 - dot(tilt, tilt), 0.04)));
    }
    const vec4 texel = texture(colour_picture, v_uv);
    const vec2 surface = texture(surface_picture, v_uv).xy;
    const vec3 base = texel.rgb * m.tint.rgb * v_colour.rgb;
    float rough = clamp(surface.x * m.tint.w, 0.08, 1.0);
    // Far away the bumps are smaller than a point: they are gone from the normals, but the surface is no smoother for it.
    const vec3 dx = dFdx(normal), dy = dFdy(normal);
    rough = sqrt(sqrt(min(pow(rough, 4.0) + min(0.5 * (dot(dx, dx) + dot(dy, dy)), 0.25), 1.0)));
    // Pictures of grass and earth tell of the gloss of one blade; a whole field of them has none against the sun.
    const float gone = m.bump > 0.0 && m.metal < 0.5 ? smoothstep(10.0, 90.0, far) : 0.0;
    rough = mix(max(rough, 0.7 * gone), 1.0, 0.6 * smoothstep(30.0, 250.0, far) * gone);
    const vec3 straight = mix(vec3(m.specular), base, m.metal), diffuse = base * (1.0 - m.metal);
    const float towards = clamp(dot(normal, to_eye), 0.02, 1.0);
    const float gloss = 1.0 - 0.75 * gone;
    const bool shines = kFull != 0u && !leaf && rough < 0.99;

    vec3 light = light_around(normal) * surface.y, shine = vec3(0.0);
    if (!leaf) {
        // The sky in it. What lies lower than the horizon is ground, not sky.
        const vec3 back = reflect(-to_eye, normal);
        const float open = clamp(back.y * 4.0 + 0.5, 0.0, 1.0) * surface.y, smooth_part = 1.0 - rough;
        const vec3 share = straight + max(vec3(smooth_part * smooth_part) - straight, 0.0) * pow(1.0 - towards, 5.0);
        const vec3 up = vec3(back.x, max(back.y, 0.0), back.z);
        shine += share * open * (rough < 0.75 ? textureLod(mirrored_sky, sky_at(normalize(up + vec3(0.0, 1e-4, 0.0))), 1.0 + rough * 8.0).rgb * frame.sky.y : light_around(back));
    }
    if (kSun != 0u) {
        const vec3 to = frame.sun.xyz;
        const float straight_on = dot(normal, to), seen = straight_on > 0.0 || leaf ? sun_seen(face) : 0.0;
        light += frame.sun_colour.rgb * seen * (leaf ? max(straight_on, 0.0) * 0.75 + 0.25 + pow(max(dot(-to_eye, to), 0.0), 3.0) * 0.8 : max(straight_on, 0.0));
        if (shines && seen > 0.0) shine += frame.sun_colour.rgb * seen * gloss * highlight(normal, to, to_eye, rough) * fresnel(straight, max(dot(normalize(to + to_eye), to_eye), 0.0));
    }
    if (kLamps != 0u) {
        const ivec2 square = ivec2(floor((v_place.xz - frame.grid.xy) * frame.grid.z));
        if (all(greaterThanEqual(square, ivec2(0))) && all(lessThan(square, ivec2(frame.size.xy)))) {
            const uint at = uint(square.y) * frame.size.x + uint(square.x), first = frame.size.x * frame.size.y * 2u + cells[at * 2u];
            const uint count = kFull != 0u ? cells[at * 2u + 1u] : min(cells[at * 2u + 1u], 4u);
            for (uint i = 0u; i < count; ++i) {
                const uint number = cells[first + i];
                const vec4 lamp = lamps[number].at, direction = lamps[number].direction, colour = lamps[number].colour;
                const vec3 way = lamp.xyz - v_place;
                const float square_far = dot(way, way), lamp_far = sqrt(square_far), q = min(lamp_far / lamp.w, 1.0), edge = 1.0 - q * q * q * q;
                const vec3 to = way / lamp_far;
                float power = smoothstep(direction.w, colour.w, dot(-to, direction.xyz)) * edge * edge / (square_far + 1.0);
                const float straight_on = dot(normal, to), lit = leaf ? max(straight_on, 0.0) * 0.8 + 0.2 : max(straight_on, 0.0);
                if (power * lit * max(colour.r, max(colour.g, colour.b)) < 0.0005) continue;
                if (kFull != 0u) {
                    power *= lamp_seen(number, face);
                    if (square_far > 9.0) power *= past_cars(lamp.xyz);
                }
                light += colour.rgb * power * lit;
                if (shines) shine += colour.rgb * power * gloss * highlight(normal, to, to_eye, rough) * fresnel(straight, max(dot(normalize(to + to_eye), to_eye), 0.0));
            }
        }
    }
    for (uint i = 0u; i < frame.size.z; ++i) {  // both head lights of a car as one, wide and flat
        const TrackCar car = frame.cars[i];
        if (car.lights.x <= 0.0) continue;
        const vec3 ahead = vec3(car.rows[0].z, car.rows[1].z, car.rows[2].z), left = vec3(car.rows[0].x, car.rows[1].x, car.rows[2].x);
        const vec3 way = vec3(car.rows[0].w, car.rows[1].w, car.rows[2].w) + ahead * 2.0 + vec3(0.0, 0.62, 0.0) - v_place;
        const float square_far = dot(way, way), along = -dot(way, ahead);
        if (along < 0.2 || square_far > 6400.0) continue;
        const float side = -dot(way, left) / along, high = -way.y / along;  // the slopes to the left and up
        const float beam = exp(-side * side * 9.0) * (1.0 - smoothstep(-0.035, 0.03, high)) * (0.35 + 0.65 * smoothstep(-0.28, -0.03, high));
        const float power = car.lights.x * 520.0 * beam / (square_far * 0.55 + 20.0) * (1.0 - smoothstep(3000.0, 6400.0, square_far));
        // The road lies flat to the light, but its grains do not: never less than a tenth.
        light += vec3(1.0, 0.95, 0.86) * power * (leaf ? 0.7 : max(dot(normal, normalize(way)), 0.1));
    }

    vec3 colour = diffuse * light + shine + base * m.metal * light * 0.3;
    if (kLamps != 0u && m.glow > 0.0) colour += ((m.flags & kGlowByColour) != 0u ? texel.rgb : texture(glow_picture, v_uv).rgb) * m.glow;
    out_colour = vec4(mix(unpackUnorm4x8(draws[draw_index].colour.x).rgb, shown(colour), v_fog), 1.0);
}
#endif
