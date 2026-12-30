#version 450
#extension GL_GOOGLE_include_directive : require
// A car's own model in the light of the scene: the lamps the game lights its cars with, its fog, and its picture of what
// a car reflects. Colours are worked out as light is, linear, and come out as the game's do. Depth is left as it is: the
// game's is cut to 16 bits, too few for the gaps in a detailed model.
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

layout(set = 1, binding = 0) uniform sampler2D reflection;  // a mirror ball seen from the camera; rougher the smaller it is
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
const uint kPaint = 0u, kChrome = 2u, kGlassKind = 3u;
const uint kTwoSided = 1u, kCutOut = 2u, kColourPicture = 4u, kNormalPicture = 8u, kSurfacePicture = 16u, kGameLight = 32u;

vec3 stored(vec3 c) { return mix(c * 12.92, 1.055 * pow(max(c, 0.0031308), vec3(1.0 / 2.4)) - 0.055, greaterThan(c, vec3(0.0031308))); }
vec3 linear(vec3 c) { return pow(c, vec3(2.2)); }

// What comes from a direction, out of the game's picture: 64 pixels wide, so it is read smoothly, not pixel by pixel.
vec3 reflected(vec3 direction, float roughness, vec3 strength) {
    const vec3 half_way = normalize(direction + vec3(0.0, 0.0, 1.0001));
    const vec2 size = vec2(textureSize(reflection, 0));
    const float level = sqrt(roughness) * float(textureQueryLevels(reflection) - 2);
    vec2 at = vec2(half_way.x, -half_way.y) * 0.485 + 0.5;
    if (level < 1.0) {
        at = at * size + 0.5;
        const vec2 cell = floor(at), f = at - cell;
        at = (cell + f * f * f * (f * (f * 6.0 - 15.0) + 10.0) - 0.5) / size;
    }
    const vec3 seen = linear(textureLod(reflection, at, level).rgb);
    // The picture cannot be brighter than white; a sky is.
    return seen * strength * (1.0 + 1.5 * dot(seen, vec3(0.333)));
}

float highlight(float to_half, float roughness) {
    const float a = roughness * roughness, k = to_half * to_half * (a * a - 1.0) + 1.0;
    return a * a / (3.14159 * k * k);
}
vec3 fresnel(vec3 straight, float towards) { return straight + (max(vec3(0.0), 1.0 - straight)) * pow(1.0 - towards, 5.0); }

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
    const uint lamp = material >> 16;  // CarModel::Lamp
    if (kWhat != kBlur && (m.flags & kGameLight) != 0u) {
        // A copy of one of the game's cars, as the game's two passes draw it: its colours as they are stored times the
        // lamps, twice, and its mirror ball on top. How much of the ball was measured beside the game's own cars.
        vec3 sum = vec3(lamp != 0u ? 0.0 : m.glow.x);
        for (int i = 0; i < 2; ++i) {
            const Light l = d.light[i];
            if (l.dif.w == 0.0) continue;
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
    roughness = clamp(roughness, 0.03, 1.0);
    // Small curved things far away would sparkle: they are as rough as their normals differ within a pixel.
    const vec3 dx = dFdx(normal), dy = dFdy(normal);
    const float spread = min(0.5 * (dot(dx, dx) + dot(dy, dy)), 0.25);
    roughness = sqrt(sqrt(min(pow(roughness, 4.0) + spread, 1.0)));

    const float towards = clamp(dot(normal, to_eye), 0.02, 1.0);
    const vec3 car_up = normalize(vec3(d.world[0].y, d.world[1].y, d.world[2].y));
    const float sky = 0.5 + 0.5 * dot(normal, car_up);

    // The game adds up its lamps at half strength and doubles the sum. That sum is what a white wall shows, so its light
    // is the same number made linear.
    vec3 sum = vec3(0.0), shine = vec3(0.0), coat_shine = vec3(0.0);
    const vec3 straight = mix(vec3(0.04), base, metal);
    const vec3 cx = dFdx(smooth_normal), cy = dFdy(smooth_normal);
    const float coat_roughness = sqrt(sqrt(min(0.0004 + min(0.5 * (dot(cx, cx) + dot(cy, cy)), 0.25), 1.0)));
    for (int i = 0; i < 2; ++i) {
        const Light l = d.light[i];
        if (l.dif.w == 0.0) continue;
        const vec3 to = normalize(l.vec.w == 0.0 ? l.vec.xyz : l.vec.xyz - v_place);
        const float lit = max(dot(to, normal), 0.0);
        sum += l.amb.rgb * mix(0.55, 1.0, sky) + l.dif.rgb * lit;
        const float on_coat = max(dot(to, smooth_normal), 0.0);
        const vec3 half_way = normalize(to + to_eye);
        const float along = max(dot(half_way, normal), 0.0);
        const vec3 lamp_light = linear(min(l.dif.rgb * 2.0, 1.5)) * lit;
        shine += lamp_light * min(highlight(along, roughness), 40.0) * fresnel(straight, max(dot(half_way, to_eye), 0.0)) * 0.6;
        coat_shine += linear(min(l.dif.rgb * 2.0, 1.5)) * on_coat * min(highlight(max(dot(half_way, smooth_normal), 0.0), coat_roughness), 60.0) * fresnel(vec3(0.04), max(dot(half_way, to_eye), 0.0));
    }
    const vec3 light = linear(sum * 2.0);
    const float hidden = mix(0.35, 1.0, smoothstep(0.0, 0.6, sky));  // the ground takes what comes from below
    const vec3 back = reflect(-to_eye, normal);
    const vec3 strength = d.ambient.rgb;

    vec3 colour = base * (1.0 - metal) * light;
    const vec3 bright = fresnel(straight, towards) * mix(1.0, 0.55, roughness);
    colour += reflected(back, roughness, strength) * bright * hidden + shine;
    // Rough metal is no mirror of the picture alone, and the flakes in a paint lie at every angle.
    if (metal > 0.0) colour += base * metal * light * max(0.35 * roughness, 0.45 * coat);
    if (coat > 0.0) {
        const float through = fresnel(vec3(0.04), clamp(dot(smooth_normal, to_eye), 0.02, 1.0)).x;
        colour = colour * (1.0 - through) + reflected(reflect(-to_eye, smooth_normal), 0.0, strength) * through * 1.6 * hidden + coat_shine;
    }
    float on = lamp == 0u ? 1.0 : lamp < 5u ? d.mat_amb[lamp - 1u] : 0.0;
    // At night a tail light has at most a third of its glow, and stays under a third of white, so that braking is seen.
    if (lamp == kTailLight) on = max(on, d.mat_amb.x / max(3.0, 1.0 + 3.0 * max(glow.r, max(glow.g, glow.b))));
    colour += glow * on;

    float covers = 1.0;
    if (kWhat == kGlass) {
        const float mirror = fresnel(vec3(0.05), towards).x;
        colour = base * light * opaque + reflected(back, roughness, strength) * mirror * 1.6 * hidden + shine;
        covers = clamp(opaque + mirror * (1.0 - opaque), 0.0, 1.0);
        if (d.ambient.a != 0.0) covers *= 0.35, colour *= 0.35;  // from the driver's seat
    }
    if (kWhat == kBlur) covers = blurred(d) * v_own.w;

    // Lighter than white fades into it instead of being cut off.
    const vec3 over = max(colour - 0.7, 0.0);
    colour = min(colour, 0.7) + 0.3 * (1.0 - exp(-over / 0.3));
    const vec3 shown = pow(max(colour, 0.0), vec3(1.0 / 2.2));
    const vec3 fog = unpackUnorm4x8(d.colour.x).rgb;
    out_colour = vec4(kWhat == kGlass ? mix(fog * covers, shown, v_fog) : mix(fog, shown, v_fog), covers);
}
