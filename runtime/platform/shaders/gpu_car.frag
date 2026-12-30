#version 450
#extension GL_GOOGLE_include_directive : require
// A car's own model in the light of the scene (gpu_car_light.glsl) and the game's fog. Depth is left as it is: the game's
// is cut to 16 bits, too few for the gaps in a detailed model.
#include "gpu_ge_draw.glsl"
layout(location = 0) in vec3 v_place;
layout(location = 1) in vec3 v_normal;
layout(location = 2) in vec4 v_tangent;
layout(location = 3) in vec2 v_uv;
layout(location = 4) in float v_fog;
layout(location = 5) in vec4 v_own;
layout(location = 6) in float v_from_axle;
layout(location = 0) out vec4 out_colour;

// PipelineKey::kind of gpu_ge.cpp, from kCar on.
layout(constant_id = 0) const uint kWhat = 0u;
const uint kSolid = 0u, kCut = 1u, kGlass = 2u, kBlur = 3u, kShadow = 4u, kUnder = 5u;

#define REFLECTION_SET 1
#include "gpu_car_light.glsl"
layout(set = 2, binding = 0) uniform sampler2D colour_picture;
layout(set = 2, binding = 1) uniform sampler2D normal_picture;
layout(set = 2, binding = 2) uniform sampler2D surface_picture;
struct Material {  // CarMaterial
    vec4 colour;
    vec4 glow;     // w: roughness
    float metal;
    uint kind, flags, unused;
};
layout(std430, set = 2, binding = 3) readonly buffer Materials { Material materials[]; };
const uint kTailLight = 2u;  // CarModel::Lamp
const uint kVertexModern = 1u << 17;  // gpu_ge_draw.hpp
const uint kPaint = 0u, kChrome = 2u, kGlassKind = 3u;
const uint kTwoSided = 1u, kCutOut = 2u, kColourPicture = 4u, kNormalPicture = 8u, kSurfacePicture = 16u, kGameLight = 32u;

vec3 stored(vec3 c) { return mix(c * 12.92, 1.055 * pow(max(c, 0.0031308), vec3(1.0 / 2.4)) - 0.055, greaterThan(c, vec3(0.0031308))); }

// How much of a turning wheel is its blur: kBlurFrom.
float blurred(GeDraw d) { return smoothstep(0.35, 1.1, abs(d.texm[0].y)); }

void main() {
    const GeDraw d = draws[draw_index];
    // The spokes give way to their blur, pixel by pixel.
    if (kWhat == kCut && v_from_axle < d.texm[0].z &&
        fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715)))) < blurred(d)) discard;
    if (kWhat == kShadow || kWhat == kUnder) {
        const float dark = kWhat == kUnder ? smoothstep(0.0, 1.0, v_uv.x) : 1.0;
        out_colour = vec4(d.material.rgb, d.material.a * dark * v_fog);
        return;
    }
    const Material m = materials[material & 0xFFFFu];
    const vec3 to_eye = normalize(-v_place);
    vec3 normal = normalize(v_normal);
    if (dot(normal, to_eye) < 0.0 && ((m.flags & kTwoSided) != 0u || kWhat == kGlass)) normal = -normal;

    const vec3 smooth_normal = normal;  // of the clear coat: a normal picture is of what lies under it
    vec3 base = m.colour.rgb, texel = vec3(1.0), glow = m.glow.rgb;
    float opaque = m.colour.a, roughness = m.glow.w, metal = m.metal, coat = 0.0;
    if (kWhat == kBlur) {
        base = v_own.rgb;
        roughness = v_uv.x;
        metal = v_uv.y;
        glow = vec3(0.0);
    } else {
        const vec4 picture = (m.flags & kColourPicture) != 0u ? texture(colour_picture, v_uv) : vec4(1.0);
        if (kWhat == kCut && (m.flags & kCutOut) != 0u && picture.a * opaque < 0.5) discard;
        if (kWhat == kGlass && (m.flags & kGameLight) != 0u && picture.a < 0.004) discard;  // the frame around a pane, in the same picture
        if ((m.flags & kNormalPicture) != 0u) {
            const vec2 tilt = texture(normal_picture, v_uv).xy * 2.0 - 1.0;
            const vec3 along = normalize(v_tangent.xyz - normal * dot(normal, v_tangent.xyz));
            const vec3 up = cross(normal, along) * (v_tangent.w < 0.0 ? -1.0 : 1.0);
            normal = normalize(along * tilt.x + up * tilt.y + normal * sqrt(max(1.0 - dot(tilt, tilt), 0.01)));
        }
        if ((m.flags & kSurfacePicture) != 0u) {
            const vec2 surface = texture(surface_picture, v_uv).xy;
            roughness *= surface.x;
            metal *= surface.y;
        }
        if (m.kind == kPaint) {
            // The colour the player chose under a clear coat; a design lies on it. Pearl shows where it is seen from the side.
            const float side = 1.0 - max(dot(normal, to_eye), 0.0);
            base = mix(d.material.rgb, d.emissive.rgb, d.emissive.a * side * side);
            metal = d.material.a;
            if ((m.flags & kColourPicture) != 0u) {
                const float covers = (m.flags & kCutOut) != 0u ? 1.0 : picture.a;  // else its alpha is the holes
                base = mix(base, picture.rgb, covers);
                metal *= 1.0 - covers;
            }
            opaque = 1.0;
            coat = 1.0;
            texel = base;
        } else {
            texel = picture.rgb;
            base *= picture.rgb;
            opaque *= picture.a;
        }
    }
    float sun = 1.0;  // what is left of the first light: with kVertexShade it is that
    if ((d.vertex.w & kVertexShade) != 0u) sun = dot(d.light[0].vec.xyz, smooth_normal) > 0.0 ? sun_left(d, v_place, smooth_normal) : 0.0;
    const uint lamp = material >> 16;  // CarModel::Lamp
    const bool copied = kWhat != kBlur && (m.flags & kGameLight) != 0u;
    if (copied && (d.vertex.w & kVertexModern) == 0u) {
        // A copy of one of the game's cars, as the game's two passes draw it: its colours as they are stored times the
        // lamps, twice, and its mirror ball on top. How much of the ball was measured beside the game's own cars.
        vec3 sum = vec3(lamp != 0u ? 0.0 : m.glow.x);
        for (int i = 0; i < 2; ++i) {
            Light l = d.light[i];
            if (l.dif.w == 0.0) continue;
            if (i == 0) l.dif.rgb *= sun, l.spec.rgb *= sun;
            const vec3 to = normalize(l.vec.w == 0.0 ? l.vec.xyz : l.vec.xyz - v_place);
            const float straight = dot(to, normal);
            sum += l.amb.rgb * m.glow.z + l.dif.rgb * stored(m.colour.rgb) * max(straight, 0.0);
            if (l.att.w == 1.0 && straight >= 0.0) sum += l.spec.rgb * m.glow.y * pow(max(dot(normalize(to + vec3(0.0, 0.0, 1.0)), normal), 1e-4), 1.0 / max(m.glow.w, 0.01));
        }
        const vec3 seen = stored(texel);
        vec3 shown = min(seen * min(sum, 1.0) * 2.0, 1.0);
        if (lamp != 0u) {  // drawn over the dark lamp only while it is on
            if (lamp > 4u || d.mat_amb[lamp - 1u] <= 0.0) discard;
            shown = seen;
        }
        const float covers = kWhat == kGlass ? opaque : 1.0;
        shown *= covers;
        shown += texture(reflection, vec2(normal.x, -normal.y) * 0.485 + 0.5, 0.0).rgb * 0.45 * m.metal * (kWhat == kGlass ? min(covers * 8.0, 1.0) : 1.0);
        const vec3 fog = unpackUnorm4x8(d.colour.x).rgb;
        out_colour = vec4(mix(fog * covers, min(shown, 1.0), v_fog), covers);
        return;
    }
    float on = lamp == 0u ? 1.0 : lamp < 5u ? d.mat_amb[lamp - 1u] : 0.0;
    // At night a tail light has at most a third of its glow, and stays under a third of white, so that braking is seen.
    if (lamp == kTailLight) on = max(on, d.mat_amb.x / max(3.0, 1.0 + 3.0 * max(glow.r, max(glow.g, glow.b))));
    CarSurface surface = CarSurface(base, glow * on, roughness, metal, coat, opaque, kWhat == kGlass, d.ambient.a != 0.0, false, 1.0, 1.0, vec2(0.0));
    if (copied) {
        surface.sheen = vec2(m.glow.y, 1.0 / max(m.glow.w, 0.01));
        surface.glow = vec3(0.0);
        if (m.kind != kPaint) surface.base = texel * linear(0.5 * (stored(m.colour.rgb) + m.glow.z));  // tyres have little but the ambient light
        game_surface(surface, m.metal > 0.0 ? 1.0 : 0.0);
        if (lamp != 0u) {  // drawn over the dark lamp only while it is on
            if (lamp > 4u || d.mat_amb[lamp - 1u] <= 0.0) discard;
            surface.base = vec3(0.0);
            surface.glow = texel;
        }
    }
    const vec3 car_up = normalize(vec3(d.world[0].y, d.world[1].y, d.world[2].y));
    float covers = 1.0;
    // The sun's shade on a mod's track scales the first light as it did before the shading moved into car_light.
    GeDraw lit = d;
    if ((d.vertex.w & kVertexShade) != 0u) lit.light[0].dif.rgb *= sun;
    const vec3 shown = car_light(lit, v_place, normal, smooth_normal, car_up, d.ambient.rgb, surface, covers);
    if (kWhat == kBlur) covers = blurred(d) * v_own.w;
    const vec3 fog = unpackUnorm4x8(d.colour.x).rgb;
    out_colour = vec4(kWhat == kGlass ? mix(fog * covers, shown, v_fog) : mix(fog, shown, v_fog), covers);
}
