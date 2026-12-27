#version 450
// What happens to the finished 3D scene before the 2D display goes on top (GpuGe::Effects). One pass per define; the
// colours are the framebuffer's, not linear light. Own code; SMAA is written from its paper (Jimenez et al., "SMAA:
// Enhanced Subpixel Morphological Antialiasing", 2012) with areas computed here instead of looked up, without the
// patterns for diagonal lines.
layout(set = 0, binding = 0) uniform sampler2D scene;    // a copy: the last pass writes to the framebuffer
layout(set = 0, binding = 1) uniform sampler2D depth;    // 0 near .. 1 sky; exactly 0 where the mirror is
layout(set = 0, binding = 2) uniform sampler2D edges;    // r: to the left neighbour, g: to the upper one
layout(set = 0, binding = 3) uniform sampler2D weights;
layout(set = 0, binding = 4) uniform sampler2D glow;     // 480x272
layout(set = 0, binding = 5) uniform sampler2D half_glow;  // blurred one way
layout(push_constant) uniform Push {
    ivec2 size;  // of the visible picture
    uint effects, blur;
    float exposure, colour, warmth, dark_corners, grain, lens, focus;  // GpuGe::Look
    float depth_far, depth_near;  // depth = far + near / distance
    uint taps;
};
layout(location = 0) out vec4 o;

const uint kFxaa = 1u, kSmaa = 2u, kGrade = 4u, kBloom = 8u, kVignette = 16u, kLook = 32u;
const ivec2 kGlowSize = ivec2(480, 272);

float luma(vec3 c) { return dot(c, vec3(0.299, 0.587, 0.114)); }

#ifdef EDGES
float luma_at(ivec2 p) { return luma(texelFetch(scene, clamp(p, ivec2(0), size - 1), 0).rgb); }
void main() {
    const ivec2 p = ivec2(gl_FragCoord.xy);
    const float here = luma_at(p), left = luma_at(p - ivec2(1, 0)), up = luma_at(p - ivec2(0, 1));
    const vec2 step_here = abs(here - vec2(left, up));
    o = vec4(0.0);
    if (max(step_here.x, step_here.y) < 0.07) return;
    // A step beside one twice as large is not seen.
    const float right = abs(here - luma_at(p + ivec2(1, 0))), down = abs(here - luma_at(p + ivec2(0, 1)));
    const float further_left = abs(left - luma_at(p - ivec2(2, 0))), further_up = abs(up - luma_at(p - ivec2(0, 2)));
    const float largest = max(max(max(step_here.x, step_here.y), max(right, down)), max(further_left, further_up));
    o.rg = vec2(greaterThanEqual(step_here, vec2(max(0.07, largest * 0.5))));
}
#endif

#ifdef WEIGHTS
const int kReach = 48;  // pixels an edge is followed each way
bvec2 edge(ivec2 p) { return any(lessThan(p, ivec2(0))) || any(greaterThanEqual(p, size)) ? bvec2(false) : greaterThan(texelFetch(edges, p, 0).rg, vec2(0.5)); }

// Of the area between y = 0 and the line from (0, from) to (reach, 0), the part above x = a..b.
float area(float from, float reach, float a, float b) {
    b = min(b, reach);
    return a >= b ? 0.0 : from * (b - a) * (1.0 - 0.5 * (a + b) / reach);
}
// The edge above (along = x) or left of (along = y) pixel p is part of a staircase. Follows it to its two ends; where
// other edges cross there tells which way the real line goes. x: how much of p shows its neighbour across the edge,
// y: how much of that neighbour shows p.
vec2 coverage(ivec2 p, ivec2 along, ivec2 across, bool horizontal) {
#define ON(q) (horizontal ? edge(q).g : edge(q).r)
#define CROSS(q) (horizontal ? edge(q).r : edge(q).g)
    int before = 0, after = 0;
    bvec2 cross_before = bvec2(CROSS(p), CROSS(p - across));  // on p's side, on the other
    while (before < kReach && !any(cross_before) && ON(p - along * (before + 1))) {
        ++before;
        cross_before = bvec2(CROSS(p - along * before), CROSS(p - along * before - across));
    }
    bvec2 cross_after = bvec2(CROSS(p + along), CROSS(p + along - across));
    while (after < kReach && !any(cross_after) && ON(p + along * (after + 1))) {
        ++after;
        cross_after = bvec2(CROSS(p + along * (after + 1)), CROSS(p + along * (after + 1) - across));
    }
    const float half_length = float(before + after + 1) * 0.5;
    const float start = 0.5 * (float(cross_before.x) - float(cross_before.y)), end = 0.5 * (float(cross_after.x) - float(cross_after.y));
    const float first = area(start, half_length, float(before), float(before) + 1.0), last = area(end, half_length, float(after), float(after) + 1.0);
    return vec2(max(first, 0.0) + max(last, 0.0), max(-first, 0.0) + max(-last, 0.0));
}
void main() {
    const ivec2 p = ivec2(gl_FragCoord.xy);
    const bvec2 e = edge(p);
    o = vec4(e.g ? coverage(p, ivec2(1, 0), ivec2(0, 1), true) : vec2(0.0), e.r ? coverage(p, ivec2(0, 1), ivec2(1, 0), false) : vec2(0.0));
}
#endif

#ifdef BRIGHT
void main() {  // the average of the pixels under this one, of what is nearly white
    const ivec2 block = size / kGlowSize, from = ivec2(gl_FragCoord.xy) * block;
    const int taps = max(block.x / 2, 1);
    vec3 sum = vec3(0.0);
    for (int y = 0; y < taps; ++y)
        for (int x = 0; x < taps; ++x) {
            const vec2 at = vec2(from) + (block.x == 1 ? vec2(0.5) : (vec2(x, y) + 0.5) * vec2(block) / float(taps));
            const float z = texelFetch(depth, ivec2(at), 0).r;
            const vec3 c = textureLod(scene, at / vec2(textureSize(scene, 0)), 0.0).rgb;
            const float share = z == 0.0 ? 0.0 : z == 1.0 ? 0.35 : 1.0;  // a white sky is large; the mirror keeps its frame
            sum += c * share * smoothstep(0.72, 1.0, max(max(c.r, c.g), c.b));
        }
    o = vec4(sum / float(taps * taps), 1.0);
}
#endif

#ifdef BLUR
void main() {
    const vec2 along = (blur == 0u ? vec2(1.0, 0.0) : vec2(0.0, 1.0)) / vec2(kGlowSize), at = gl_FragCoord.xy / vec2(kGlowSize);
    vec3 sum = vec3(0.0);
    float all = 0.0;
    for (int i = -8; i <= 8; ++i) {
        const float x = float(i) * 2.0, w = exp(-x * x / 90.0);
        const vec2 q = at + along * (x + (i == 0 ? 0.0 : 0.5));  // between two pixels
        sum += w * (blur == 0u ? textureLod(glow, q, 0.0).rgb : textureLod(half_glow, q, 0.0).rgb);
        all += w;
    }
    o = vec4(sum / all, 1.0);
}
#endif

#ifdef FINAL
vec3 colour_at(ivec2 p) { return texelFetch(scene, clamp(p, ivec2(0), size - 1), 0).rgb; }
vec3 between(vec2 p) { return textureLod(scene, clamp(p, vec2(0.5), vec2(size) - 0.5) / vec2(textureSize(scene, 0)), 0.0).rgb; }

vec3 smaa(ivec2 p, vec3 c) {
    const vec4 own = texelFetch(weights, p, 0);
    const float down = p.y + 1 < size.y ? texelFetch(weights, p + ivec2(0, 1), 0).g : 0.0, right = p.x + 1 < size.x ? texelFetch(weights, p + ivec2(1, 0), 0).a : 0.0;
    const vec4 w = vec4(own.r, down, own.b, right);  // of the neighbours above, below, left, right
    if (max(max(w.x, w.y), max(w.z, w.w)) < 0.002) return c;
    if (max(w.x, w.y) >= max(w.z, w.w)) return c * (1.0 - w.x - w.y) + colour_at(p - ivec2(0, 1)) * w.x + colour_at(p + ivec2(0, 1)) * w.y;
    return c * (1.0 - w.z - w.w) + colour_at(p - ivec2(1, 0)) * w.z + colour_at(p + ivec2(1, 0)) * w.w;
}

// Finds the edge a pixel lies on from the brightness around it, walks to its ends and moves the pixel across the edge
// by as much as its place on it asks for.
vec3 fxaa(ivec2 p, vec3 c) {
    float l[9];
    for (int i = 0; i < 9; ++i) l[i] = i == 4 ? luma(c) : luma(colour_at(p + ivec2(i % 3, i / 3) - 1));
    const float most = max(max(max(l[1], l[7]), max(l[3], l[5])), l[4]), least = min(min(min(l[1], l[7]), min(l[3], l[5])), l[4]);
    const float range = most - least;
    if (range < max(0.05, most * 0.125)) return c;
    const float across_y = abs(l[0] + l[6] - 2.0 * l[3]) + 2.0 * abs(l[1] + l[7] - 2.0 * l[4]) + abs(l[2] + l[8] - 2.0 * l[5]);
    const float across_x = abs(l[0] + l[2] - 2.0 * l[1]) + 2.0 * abs(l[3] + l[5] - 2.0 * l[4]) + abs(l[6] + l[8] - 2.0 * l[7]);
    const bool level = across_y >= across_x;
    const float one = level ? l[1] : l[3], two = level ? l[7] : l[5];
    const bool first = abs(one - l[4]) >= abs(two - l[4]);
    const vec2 across = (level ? vec2(0.0, 1.0) : vec2(1.0, 0.0)) * (first ? -1.0 : 1.0), along = level ? vec2(1.0, 0.0) : vec2(0.0, 1.0);
    const float middle = 0.5 * (l[4] + (first ? one : two)), enough = 0.25 * abs((first ? one : two) - l[4]);
    const vec2 centre = vec2(p) + 0.5, on_edge = centre + across * 0.5;
    vec2 reach = vec2(0.0), ends = vec2(0.0);  // backwards, forwards
    for (int side = 0; side < 2; ++side) {
        for (int i = 0; i < 14; ++i) {
            reach[side] += i < 8 ? 1.0 : 3.0;
            ends[side] = luma(between(on_edge + along * reach[side] * (side == 0 ? -1.0 : 1.0))) - middle;
            if (abs(ends[side]) >= enough) break;
        }
    }
    const float nearest = min(reach.x, reach.y), end = reach.x < reach.y ? ends.x : ends.y;
    const float shift = (end < 0.0) != (l[4] - middle < 0.0) ? 0.5 - nearest / (reach.x + reach.y) : 0.0;
    const float around = (2.0 * (l[1] + l[3] + l[5] + l[7]) + l[0] + l[2] + l[6] + l[8]) / 12.0;
    const float spot = smoothstep(0.0, 1.0, clamp(abs(around - l[4]) / range, 0.0, 1.0));  // single pixels
    return between(centre + across * max(shift, spot * spot * 0.6));
}

// Out of focus a point becomes a disc. How large, in picture heights: as with a lens, by how far 1/distance is from that
// of what is in focus, which is how far the depths are apart.
float near_ness(vec2 at) { return (textureLod(depth, clamp(at, vec2(0.5), vec2(size) - 0.5) / vec2(textureSize(depth, 0)), 0.0).r - depth_far) / depth_near; }
float disc(float nearness, float sharp) { return min(abs(nearness - sharp) * lens * 0.22, lens * 0.035); }
vec3 out_of_focus(vec2 at, vec3 c) {
    const float sharp = focus > 0.0 ? 1.0 / focus : near_ness(vec2(size) * 0.5);
    const float own = near_ness(at), own_disc = disc(own, sharp) * float(size.y), most = lens * 0.035 * float(size.y);
    vec3 sum = c;
    float all = 1.0;
    for (uint i = 1u; i <= taps; ++i) {
        const float r = most * sqrt(float(i) / float(taps)), turn = float(i) * 2.39996323;
        const vec2 q = at + r * vec2(cos(turn), sin(turn));
        const float there = near_ness(q);
        float reach = disc(there, sharp) * float(size.y);
        if (there < own) reach = min(reach, own_disc);  // what lies behind does not spread over what is in front
        const float share = smoothstep(r - 1.0 - most * 0.04, r + 1.0 + most * 0.04, reach);
        sum += mix(sum / all, between(q), share);
        all += 1.0;
    }
    return sum / all;
}
float noise(ivec2 p) { return fract(sin(dot(vec2(p), vec2(12.9898, 78.233))) * 43758.5453); }

void main() {
    const ivec2 p = ivec2(gl_FragCoord.xy);
    o = texelFetch(scene, p, 0);
    if (p.x >= size.x) return;
    vec3 c = o.rgb;
    if ((effects & kSmaa) != 0u) c = smaa(p, c);
    else if ((effects & kFxaa) != 0u) c = fxaa(p, c);
    const vec2 at = gl_FragCoord.xy / vec2(size);
    if ((effects & kLook) != 0u && lens > 0.0 && depth_near != 0.0) c = out_of_focus(gl_FragCoord.xy, c);
    if ((effects & kBloom) != 0u && texelFetch(depth, p, 0).r != 0.0) c += textureLod(glow, at, 0.0).rgb * 0.45 * (1.0 - c);
    if ((effects & kGrade) != 0u) {
        c = mix(c, c * c * (3.0 - 2.0 * c), 0.25);  // contrast
        const float light = luma(c), dull = 1.0 - (max(max(c.r, c.g), c.b) - min(min(c.r, c.g), c.b));
        c = mix(vec3(light), c, 1.0 + 0.22 * dull);  // strong colours stay as they are
        c += mix(vec3(-0.008, -0.002, 0.010), vec3(0.012, 0.004, -0.012), light);  // cool shadows, warm light
    }
    if ((effects & kVignette) != 0u) c *= 1.0 - 0.3 * smoothstep(0.5, 1.1, length((at - 0.5) * vec2(1.7, 1.2)));
    if ((effects & kLook) != 0u) {
        c = pow(min(pow(max(c, 0.0), vec3(2.2)) * exp2(exposure), vec3(1.0)), vec3(1.0 / 2.2));
        c = max(mix(vec3(luma(c)), c, 1.0 + colour), 0.0);
        c *= mix(vec3(1.0), warmth > 0.0 ? vec3(1.06, 0.99, 0.80) : vec3(0.84, 0.97, 1.08), abs(warmth));
        c *= 1.0 - 0.75 * dark_corners * smoothstep(0.35, 1.1, length((at - 0.5) * vec2(1.7, 1.2)));
        const ivec2 q = ivec2(gl_FragCoord.xy * 1080.0 / float(max(size.y, 1080)));  // as large in a large photo
        c += (noise(q) + noise(q + 1013) - 1.0) * 0.16 * grain * (1.0 - 0.6 * luma(c));
    }
    if ((effects & (kBloom | kGrade | kVignette | kLook)) != 0u)  // no bands in smooth skies
        c += (fract(52.9829189 * fract(dot(vec2(p), vec2(0.06711056, 0.00583715)))) - 0.5) / 255.0;
    o.rgb = clamp(c, 0.0, 1.0);
}
#endif
