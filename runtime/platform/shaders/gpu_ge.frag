#version 450
#extension GL_GOOGLE_include_directive : require
// GE pixel processing up to the blend, in the exact renderer's integer arithmetic (ge/softraster). Depth, stencil
// and blending are the pipeline's; the source blend factor is applied here. With CAR it is one of the game's cars under
// modern light, which it has from gpu_car_light.glsl.
#include "gpu_ge_draw.glsl"
layout(set = 1, binding = 0) uniform sampler2D tex;
layout(set = 1, binding = 1) uniform sampler2D odd_levels;  // below each other: those that are no half of the last; or a
                                                            // drawing
layout(location = 0) in vec4 v_colour;
layout(location = 1) flat in vec4 v_flat;
layout(location = 2) in vec4 v_uvqf;
layout(location = 3) flat in ivec2 v_level;  // TEXLEVEL mode, bias in 1/16
layout(location = 4) flat in vec4 v_part;
layout(location = 0) out vec4 out_colour;
#ifdef CAR
layout(location = 5) in vec3 v_place;
layout(location = 6) in vec3 v_normal;
layout(location = 7) in vec2 v_shine;
#define REFLECTION_SET 2
#include "gpu_car_light.glsl"
const uint kCarTwoSided = 1u, kCarBlended = 2u, kCarInside = 4u;  // Push::material
#endif

int ge_log16(float f) { return int(floatBitsToUint(f) >> 19 & 0xFFFu) - 127 * 16; }

bool passes(uint func, uint a, uint b) {
    switch (func) {
    case 0u: return false;
    case 1u: return true;
    case 2u: return a == b;
    case 3u: return a != b;
    case 4u: return a < b;
    case 5u: return a <= b;
    case 6u: return a > b;
    default: return a >= b;
    }
}

ivec2 wrapped(ivec2 at, ivec2 size, uint flags) {
    return ivec2((flags & kFragWrapU) != 0u ? clamp(at.x, 0, size.x - 1) : at.x & (size.x - 1),
                 (flags & kFragWrapV) != 0u ? clamp(at.y, 0, size.y - 1) : at.y & (size.y - 1));
}
ivec2 odd_size(const GeDraw d, int level) {
    const uint s = d.colour_test[2 + level / 4] >> (8 * (level & 3));
    return ivec2(1 << (s & 15u), 1 << (s >> 4 & 15u));
}
ivec4 sample_level(const GeDraw d, vec2 uv, int level, bool linear) {
    const uint flags = d.flags.x;
    const int first_odd = int(d.tex.z >> 8);
    const bool odd = level >= first_odd;
    const ivec2 size = odd ? odd_size(d, level) : textureSize(tex, level), at = ivec2(uv * vec2(size) * 16.0);
    ivec2 origin = ivec2(0);
    for (int i = first_odd; i < level; ++i) origin.y += odd_size(d, i).y;
#define texel(at, size, level, flags) ivec4((odd ? texelFetch(odd_levels, origin + wrapped(at, size, flags), 0) \
                                                 : texelFetch(tex, wrapped(at, size, flags), level)) * 255.0 + 0.5)
    if (!linear) return texel(at >> 4, size, level, flags);
    const ivec2 b = at - 8, f = b & 15, p = b >> 4;
    const ivec4 top = (texel(p, size, level, flags) * (16 - f.x) + texel(p + ivec2(1, 0), size, level, flags) * f.x) >> 4;
    const ivec4 low = (texel(p + ivec2(0, 1), size, level, flags) * (16 - f.x) + texel(p + ivec2(1, 1), size, level, flags) * f.x) >> 4;
    return (top * (16 - f.y) + low * f.y) >> 4;
}
// Magnified pictures without the blur of plain filtering: finds the direction of the edge a pixel lies on, averages
// along it rather than across, and makes the step between the two sides as steep as the resolution allows.
// `crisp`: how much of that last part, for text and drawings; photographs of cars and tracks take less.
ivec4 upscaled(const GeDraw d, vec2 uv, vec2 texels_per_pixel, float crisp) {
    const ivec2 size = textureSize(tex, 0);
    const vec2 at = uv * vec2(size) - 0.5;
    const ivec2 base = ivec2(floor(at));
    const vec2 part = at - vec2(base);
    ivec2 low = ivec2(-1 << 20), high = ivec2(1 << 20);  // the neighbours in the texture are other pictures
    if (v_part.z > v_part.x && v_part.w > v_part.y) {
        low = ivec2(floor(v_part.xy * vec2(size) + 0.01));
        high = max(ivec2(ceil(v_part.zw * vec2(size) - 0.01)) - 1, low);
    }
    const bool has_alpha = (d.flags.x & kFragTexAlpha) != 0u;
    vec4 t[16], plain = vec4(0.0);
    float light[16];
    for (int i = 0; i < 16; ++i) {
        t[i] = texelFetch(tex, wrapped(clamp(base + ivec2(i & 3, i >> 2) - 1, low, high), size, d.flags.x), 0);
        if (all(lessThanEqual(abs(vec2(i & 3, i >> 2) - 1.0 - part), vec2(1.0)))) {
            const vec2 near = 1.0 - abs(vec2(i & 3, i >> 2) - 1.0 - part);
            plain += t[i] * near.x * near.y;
        }
        if (!has_alpha) t[i].a = 1.0;
        t[i].rgb *= t[i].a;  // what is transparent has no colour to give
        light[i] = dot(t[i].rgb, vec3(0.3, 0.6, 0.1)) + 0.5 * t[i].a;
    }
    // Structure tensor of the nine cells around the pixel, nearer ones counting more.
    vec3 tensor = vec3(0.0);
    for (int y = 0; y < 3; ++y)
        for (int x = 0; x < 3; ++x) {
            const int i = y * 4 + x;
            const float dx = light[i + 1] + light[i + 5] - light[i] - light[i + 4], dy = light[i + 4] + light[i + 5] - light[i] - light[i + 1];
            const vec2 away = vec2(x, y) - 0.5 - part;
            tensor += vec3(dx * dx, dy * dy, dx * dy) * exp(-dot(away, away));
        }
    const float sum = tensor.x + tensor.y, spread = length(vec2(tensor.x - tensor.y, 2.0 * tensor.z));
    const float edge = sum > 1e-5 ? spread / sum : 0.0;  // 1: a clean edge, 0: no direction
    const float turn = 0.5 * atan(2.0 * tensor.z, tensor.x - tensor.y + 1e-9);
    const vec2 across = vec2(cos(turn), sin(turn));

    vec4 total = vec4(0.0), least = vec4(1.0), most = vec4(0.0);
    float weights = 0.0;
    for (int i = 0; i < 16; ++i) {
        const vec2 o = vec2(i & 3, i >> 2) - 1.0 - part;
        const float u = dot(o, across), v = dot(o, vec2(-across.y, across.x)) * mix(1.0, 0.55, edge);
        const float q = min(u * u + v * v, 4.0), x = 3.14159265 * sqrt(max(q, 1e-6));
        const float w = 2.0 * sin(x) * sin(0.5 * x) / (x * x) * step(q, 3.99);  // Lanczos
        total += t[i] * w;
        weights += w;
        if (abs(o.x) < 1.0 && abs(o.y) < 1.0) {  // no rings around edges
            least = min(least, t[i]);
            most = max(most, t[i]);
        }
    }
    vec4 c = clamp(total / weights, least, most);
    const float steep = 1.0 + crisp * edge * clamp(0.5 / max(texels_per_pixel.x, texels_per_pixel.y) - 0.5, 0.0, 1.5);
    c = clamp((least + most) * 0.5 + (c - (least + most) * 0.5) * steep, least, most);
    c.rgb = c.a > 0.004 ? min(c.rgb / c.a, 1.0) : plain.rgb;  // some draws show it all the same
    if (!has_alpha) c.a = plain.a;
    return ivec4(c * 255.0 + 0.5);
}

// One of our drawings: colour multiplied by alpha, so that edges take no colour from what is clear beside them. It
// covers the part of the texture the game shows; what lies beyond repeats its edge.
ivec4 sample_drawing(const GeDraw d, vec2 uv, vec2 across, vec2 down) {
    const vec2 share = uintBitsToFloat(d.colour_test.zw), size = vec2(d.tex.xy), slope = max(abs(across), abs(down)) * size;
    const float level = clamp(log2(max(max(slope.x, slope.y), 1e-6)), 0.0, float(d.tex.z & 255u));
    const vec2 middle = 0.5 / vec2(textureSize(odd_levels, int(ceil(level - 0.01))));
    vec2 at = uv / share;
    if ((d.flags.x & kFragWrapU) != 0u || share.x < 1.0) at.x = clamp(at.x, middle.x, 1.0 - middle.x);
    if ((d.flags.x & kFragWrapV) != 0u || share.y < 1.0) at.y = clamp(at.y, middle.y, 1.0 - middle.y);
    vec4 c = textureLod(odd_levels, at, level);
    if (c.a > 0.0) c.rgb = min(c.rgb / c.a, 1.0);
    return ivec4(c * 255.0 + 0.5);
}

ivec4 sample_texture(const GeDraw d) {
    // The GE takes its level from the screen-space slope of u/w and v/w, over 1/w at the pixel.
    const float q = v_uvqf.z * gl_FragCoord.w;
    const vec2 st = v_uvqf.xy * gl_FragCoord.w, slope = max(abs(dFdx(st)), abs(dFdy(st))) * vec2(d.tex.xy);
    // An HD pack's picture has its own size and levels: the level comes from its own slope.
    const bool hd = (d.flags.x & kFragHd) != 0u;
    // Task 3 ruling: keep the game's own level bias for HD pictures in mode 0, as the originals have it.
    int detail = hd ? (v_level.x == 0 ? v_level.y : 0) : v_level.y;
    if (hd || v_level.x == 0) detail += ge_log16(max(slope.x, slope.y)) - ge_log16(q);
    else if (v_level.x == 2) detail += 16 + d.lod.x - ge_log16(q);
    const uint filt = d.tex.w;
    const bool linear = detail > 0 ? (filt & 1u) != 0u : (filt & 0x100u) != 0u;
    const vec2 uv = v_uvqf.xy / v_uvqf.z;
    const vec2 across = dFdx(uv), down = dFdy(uv);  // outside any branch, as derivatives must be
    if ((d.flags.x & kFragDrawing) != 0u) return sample_drawing(d, uv, across, down);
    const int top = int(d.tex.z & 255u);
    const bool flat_picture = v_part.z > v_part.x;
    if (!hd && upscale > (flat_picture ? 0u : 1u)) {
        const vec2 step = max(abs(across), abs(down)) * vec2(d.tex.xy);
        if (max(step.x, step.y) < 0.75) return upscaled(d, uv, step, flat_picture ? 1.0 : 0.3);
    }
    if (detail <= 0 || top == 0 || (filt & 4u) == 0u) return sample_level(d, uv, 0, linear);
    const bool blend = (filt & 2u) != 0u;
    if (anisotropy > 1u && (hd || v_level.x == 0)) {
        // Several samples along the pixel's long axis on the texture, from the level its short axis asks for.
        const vec2 size = vec2(d.tex.xy);
        const float x = length(across * size), y = length(down * size), longest = max(x, y);
        const float ratio = clamp(longest / max(min(x, y), 1e-6), 1.0, float(anisotropy));
        const int count = int(ceil(ratio - 0.01)), fine = clamp(detail - int(log2(ratio) * 16.0), 0, top * 16);
        const vec2 axis = x > y ? across : down;
        ivec4 sum = ivec4(0);
        for (int i = 0; i < count; ++i) {
            const vec2 p = uv + axis * ((float(i) + 0.5) / float(count) - 0.5);
            const int l = fine >> 4, f = fine & 15;
            const ivec4 t = sample_level(d, p, l, true);
            sum += f == 0 || l == top ? t * 16 : t * (16 - f) + sample_level(d, p, l + 1, true) * f;
        }
        return sum / (16 * count);
    }
    const int at = min(detail, top * 16) + (blend ? 0 : 8), level = min(at >> 4, top), part = blend ? at & 15 : 0;
    const ivec4 c = sample_level(d, uv, level, linear);
    return part == 0 || level == top ? c : (c * (16 - part) + sample_level(d, uv, level + 1, linear) * part) >> 4;
}

ivec4 bytes(uint c) { return ivec4(c & 255u, c >> 8 & 255u, c >> 16 & 255u, c >> 24); }

void main() {
    const GeDraw d = draws[draw_index];
    const uint flags = d.flags.x;
    ivec4 c = ivec4(((flags & kFragFlat) != 0u ? v_flat : v_colour) * 255.0 + 0.5);
    const uint z = uint(clamp(floor(gl_FragCoord.z * 65535.0 + 0.01), 0.0, 65535.0));
    gl_FragDepth = float(z) / 65535.0;
    if ((flags & kFragClear) != 0u) {
        out_colour = vec4(c) / 255.0;
        return;
    }
    if (z < (d.flags.w & 0xFFFFu) || z > d.flags.w >> 16) discard;

#ifdef CAR
    vec3 texel = vec3(255.0);
#endif
    if ((flags & kFragTexture) != 0u) {
        const ivec4 t = sample_texture(d), p = c;
        const bool alpha = (flags & kFragTexAlpha) != 0u;
        const int twice = (flags & kFragDouble) != 0u ? 2 : 1;
        const uint func = flags >> 12 & 7u;
        if (func == 0u) c.rgb = ((p.rgb + 1) * t.rgb * twice) >> 8;
        else if (func == 1u) c.rgb = alpha ? (((p.rgb + 1) * (255 - t.a) + (t.rgb + 1) * t.a) * twice) >> 8 : t.rgb * twice;
        else if (func == 2u) c.rgb = (((255 - t.rgb) * p.rgb + t.rgb * bytes(d.colour.y).rgb + 255) * twice) >> 8;
        else if (func == 3u) c.rgb = t.rgb * twice;
        else c.rgb = (p.rgb + t.rgb) * twice;
        c.rgb = min(c.rgb, 255);
        if (alpha && func != 1u) c.a = func == 3u ? t.a : ((p.a + 1) * t.a) >> 8;
#ifdef CAR
        texel = t.rgb;
#endif
    }
#ifdef CAR
    const vec3 to_eye = normalize(-v_place), face = normalize(cross(dFdx(v_place), dFdy(v_place)));
    const bool has_normal = dot(v_normal, v_normal) > 0.01;
    vec3 normal = has_normal ? normalize(v_normal) : face;
    if ((!has_normal || (material & (kCarTwoSided | kCarBlended)) != 0u) && dot(normal, to_eye) < 0.0) normal = -normal;
    GeDraw lit = d;
    if ((d.vertex.w & kVertexShade) != 0u) lit.light[0].dif.rgb *= sun_left(d, v_place, normal);  // the first light is the sun
    const float opaque = min(float(c.a) / (d.flags.y == 0x200u ? 127.0 : 255.0), 1.0);
    const bool lighted = (d.vertex.w & kVertexLighting) != 0u, window = (material & kCarBlended) != 0u && v_shine.y > 0.5;
    CarSurface surface = CarSurface(linear(texel / 255.0) * linear(v_colour.rgb), vec3(0.0), 1.0, 0.0, 0.0, opaque,
                                    window, (material & kCarInside) != 0u, !lighted, 1.0, 1.0,
                                    lighted ? d.mat_spec.yw : vec2(0.0));
    game_surface(surface, v_shine.y > 0.5 ? v_shine.x : 0.0);
    float covers = 1.0;
    const vec3 shown = car_light(lit, v_place, normal, normal, d.texm[1].xyz, d.texm[2].xyz, surface, covers);
    c.rgb = ivec3(shown * 255.0 + 0.5);
#endif
    if ((flags & kFragAlphaTest) != 0u) {
        const uint mask = d.colour.w >> 8 & 255u;
        if (!passes(flags >> 16 & 7u, uint(c.a) & mask, d.colour.w & mask)) discard;
    }
    if ((flags & kFragFog) != 0u) {
        const int f = int(min(floor(v_uvqf.w * 256.0), 255.0));
        c.rgb = (c.rgb * f + bytes(d.colour.x).rgb * (255 - f) + 255) >> 8;
    }
    if ((flags & kFragColourTest) != 0u) {
        const uint mask = d.colour_test.y, rgb = uint(c.r | c.g << 8 | c.b << 16) & mask;
        if (!passes(flags >> 20 & 3u, rgb, d.colour_test.x & mask)) discard;
    }

    vec4 o = vec4(c) / 255.0;
    const ivec2 pixel = ivec2(gl_FragCoord.xy) / int(scale) & 3;
    const int dither = (flags & kFragDither) != 0u ? int(d.dither[pixel.y] << (28 - 4 * pixel.x)) >> 28 : 0;
    if ((flags & kFragQuantise) != 0u) {
        // What a 16-bit framebuffer keeps of an opaque pixel, expanded again.
        const ivec3 v = clamp(c.rgb + dither, 0, 255);
        const uint format = flags >> 24 & 3u;
        if (format == 0u) o.rgb = vec3(v >> ivec3(3, 2, 3)) / vec3(31.0, 63.0, 31.0);
        else if (format == 1u) o.rgb = vec3(v >> 3) / 31.0;
        else if (format == 2u) o.rgb = vec3(v >> 4) / 15.0;
    }
#ifdef CAR
    if (window) {
        // Its colour is multiplied by what it hides already; the fog is not.
        if ((flags & kFragFog) != 0u) o.rgb = mix(bytes(d.colour.x).rgb / 255.0 * covers, shown, clamp(v_uvqf.w, 0.0, 1.0));
        out_colour = vec4(o.rgb, covers);
        return;
    }
#endif
    const float a = o.a;
    switch (d.flags.z) {  // source factor applied here; others are the pipeline's
    case 2u: o.rgb *= a; break;
    case 3u: o.rgb *= 1.0 - a; break;
    case 6u: o.rgb *= min(2.0 * a, 1.0); break;
    case 7u: o.rgb *= max(1.0 - 2.0 * a, 0.0); break;
    case 10u: o.rgb *= vec3(bytes(d.colour.z).rgb) / 255.0; break;
    }
    // Output alpha: 0x100 the alpha, 0x200 twice the alpha, else the byte a stencil operation stores.
    o.a = d.flags.y == 0x100u ? a : d.flags.y == 0x200u ? min(2.0 * a, 1.0) : float(d.flags.y) / 255.0;
    out_colour = o;
}
