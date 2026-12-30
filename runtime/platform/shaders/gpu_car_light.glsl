// The light on a car, for the models of mods (gpu_car.frag) and with modern lighting for the game's own (gpu_ge.frag): the
// lamps the game lights its cars with, and its picture of what a car reflects. Colours are worked out as light is, linear.
// Whoever includes this says where the picture is: REFLECTION_SET.
layout(set = REFLECTION_SET, binding = 0) uniform sampler2D reflection;  // a mirror ball seen from the camera; rougher the smaller it is

vec3 linear(vec3 c) { return pow(c, vec3(2.2)); }

// What a surface mirrors, by the direction half way between that and the eye, out of the game's picture: 64 pixels wide, so
// it is read smoothly, not pixel by pixel.
vec3 reflected(vec3 half_way, float roughness, vec3 strength) {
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
vec3 fresnel(vec3 straight, float towards, float edge) { return straight + (max(vec3(0.0), edge - straight)) * pow(1.0 - towards, 5.0); }

struct CarSurface {
    vec3 base;           // as light, not as stored
    vec3 glow;           // its own light
    float roughness, metal;
    float coat;          // 1 under clear coat
    float opaque;        // of glass
    bool glass, inside;  // inside: seen from the driver's seat
    bool painted;        // its light is in its picture: only how bright the day is counts
    float edge;          // how much it mirrors at most where it is seen from the side: the game's few corners make those places wide
    float shine;         // how much of its surroundings it sees, 0 where the car hides them
    vec2 sheen;          // of the game's paint: a wide highlight in its own colour, how strong and how sharp
};
// One of the game's own: a picture with its light painted in, and how much of its reflections the game draws over it.
void game_surface(inout CarSurface s, float shine) {
    s.metal = s.coat = 0.0;
    s.roughness = s.glass ? 0.08 : 0.9;
    s.shine = 2.2 * shine;
    if (shine == 0.0) return;
    s.edge = 0.12;
    if (s.glass) {  // a window's picture has the pillars and seals around it too, whose alpha is that of a solid thing
        s.shine = shine * mix(1.3, 0.3, smoothstep(0.75, 0.98, s.opaque));
        return;
    }
    // The game adds its reflections to the stored colour, which makes a light paint much lighter; its pictures count on it.
    s.base = max(s.base, min(s.base * 1.55, 0.9));
    s.metal = 0.3 * min(shine, 1.0);
    s.roughness = 0.35;
    s.coat = min(shine, 1.0);
}

// As stored. `normal` is a unit vector towards the camera's side, `smooth_normal` that of the clear coat, `up` the car's;
// `strength`: how much of the picture is reflected; `covers`: how much glass hides, whose colour is multiplied by it.
vec3 car_light(const GeDraw d, vec3 place, vec3 normal, vec3 smooth_normal, vec3 up, vec3 strength, CarSurface s, inout float covers) {
    const vec3 to_eye = normalize(-place);
    if (s.edge < 1.0) {  // between the game's few corners a normal may point away from the eye: it is bent back
        const float away = min(dot(normal, to_eye) - 0.05, 0.0);
        normal = smooth_normal = normalize(normal - to_eye * away);
    }
    const vec3 base = s.base;
    const float metal = s.metal, coat = s.coat, opaque = s.opaque;
    float roughness = clamp(s.roughness, 0.03, 1.0);
    // Small curved things far away would sparkle: they are as rough as their normals differ within a pixel.
    const vec3 dx = dFdx(normal), dy = dFdy(normal);
    const float spread = min(0.5 * (dot(dx, dx) + dot(dy, dy)), 0.25);
    roughness = sqrt(sqrt(min(pow(roughness, 4.0) + spread, 1.0)));

    const float towards = clamp(dot(normal, to_eye), 0.02, 1.0);
    const float sky = 0.5 + 0.5 * dot(normal, up);

    // The game adds up its lamps at half strength and doubles the sum. That sum is what a white wall shows, so its light
    // is the same number made linear.
    vec3 all_light = vec3(0.0), sum = vec3(0.0), shine = vec3(0.0), coat_shine = vec3(0.0);
    const vec3 straight = mix(vec3(0.04), base, metal);
    const vec3 cx = dFdx(smooth_normal), cy = dFdy(smooth_normal);
    const float coat_roughness = sqrt(sqrt(min(0.0004 + min(0.5 * (dot(cx, cx) + dot(cy, cy)), 0.25), 1.0)));
    for (int i = 0; i < 2; ++i) {
        const Light l = d.light[i];
        if (l.dif.w == 0.0) continue;
        const vec3 to = normalize(l.vec.w == 0.0 ? l.vec.xyz : l.vec.xyz - place);
        const float lit = max(dot(to, normal), 0.0);
        sum += l.amb.rgb * mix(0.55, 1.0, sky) + l.dif.rgb * lit;
        all_light += l.amb.rgb + l.dif.rgb;
        const float on_coat = max(dot(to, smooth_normal), 0.0);
        const vec3 half_way = normalize(to + to_eye);
        const float along = max(dot(half_way, normal), 0.0);
        if (s.sheen.x > 0.0 && l.att.w == 1.0 && lit > 0.0) sum += l.spec.rgb * s.sheen.x * pow(max(along, 1e-4), s.sheen.y);
        const vec3 lamp_light = linear(min(l.dif.rgb * 2.0, 1.5)) * lit;
        shine += lamp_light * min(highlight(along, roughness), 40.0) * fresnel(straight, max(dot(half_way, to_eye), 0.0), 1.0) * 0.6;
        coat_shine += linear(min(l.dif.rgb * 2.0, 1.5)) * on_coat * min(highlight(max(dot(half_way, smooth_normal), 0.0), coat_roughness), 60.0) * fresnel(vec3(0.04), max(dot(half_way, to_eye), 0.0), 1.0);
    }
    vec3 light = linear(sum * 2.0);
    if (s.painted) light = linear(min(all_light / 0.67, 1.0));  // about that much is there by day on the game's courses
    strength *= s.shine;
    shine *= min(s.shine, 1.0);
    const float hidden = mix(0.35, 1.0, smoothstep(0.0, 0.6, sky));  // the ground takes what comes from below
    // On the game's cars its picture lies as the game lays it, as if seen from afar: what lies ahead is on its black rim.
    const vec3 half_way_back = s.edge < 1.0 ? normal : normalize(reflect(-to_eye, normal) + vec3(0.0, 0.0, 1.0001));
    const vec3 half_way_coat = s.edge < 1.0 ? smooth_normal : normalize(reflect(-to_eye, smooth_normal) + vec3(0.0, 0.0, 1.0001));

    vec3 colour = base * (1.0 - metal) * light;
    const vec3 bright = fresnel(straight, towards, s.edge) * mix(1.0, 0.55, roughness);
    colour += reflected(half_way_back, roughness, strength) * bright * hidden + shine;
    // Rough metal is no mirror of the picture alone, and the flakes in a paint lie at every angle.
    if (metal > 0.0) colour += base * metal * light * max(0.35 * roughness, 0.45 * coat);
    if (coat > 0.0) {
        const float through = fresnel(vec3(0.04), clamp(dot(smooth_normal, to_eye), 0.02, 1.0), s.edge).x;
        colour = colour * (1.0 - through) + reflected(half_way_coat, 0.0, strength) * through * 1.6 * hidden + coat_shine;
    }
    colour += s.glow;

    if (s.glass) {
        const float mirror = fresnel(vec3(0.05), towards, s.edge).x;
        colour = base * light * opaque + reflected(half_way_back, roughness, strength) * mirror * 1.6 * hidden + shine;
        covers = clamp(opaque + mirror * (1.0 - opaque), 0.0, 1.0);
        if (s.inside) covers *= 0.35, colour *= 0.35;
    }

    // Lighter than white fades into it instead of being cut off.
    const vec3 over = max(colour - 0.7, 0.0);
    colour = min(colour, 0.7) + 0.3 * (1.0 - exp(-over / 0.3));
    return pow(max(colour, 0.0), vec3(1.0 / 2.2));
}
