// GT runtime: PSP GE vertex decode, lighting, viewport (MIT; see THIRD_PARTY.md).
// Formulas adapted from lcs-recomp ge_renderer.cpp (MIT, commit ab91e87).
#include "ge/vertex.hpp"

#include <algorithm>
#include <cmath>

namespace gt::ge {
namespace {

inline uint32_t data24(uint32_t word) { return word & 0x00FFFFFFu; }
inline uint16_t ld16(const uint8_t* p) {
    return static_cast<uint16_t>(p[0] | (static_cast<uint16_t>(p[1]) << 8));
}
inline uint32_t ld32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}
inline uint8_t x4(uint32_t v) { v &= 15u; return static_cast<uint8_t>((v << 4) | v); }
inline uint8_t x5(uint32_t v) { v &= 31u; return static_cast<uint8_t>((v << 3) | (v >> 2)); }
inline uint8_t x6(uint32_t v) { v &= 63u; return static_cast<uint8_t>((v << 2) | (v >> 4)); }

struct Color { uint8_t r = 255, g = 255, b = 255, a = 255; };

Color unpack16(uint16_t p, uint32_t fmt) {
    if (fmt == 0) return {x5(p), x6(p >> 5), x5(p >> 11), 255};
    if (fmt == 1) return {x5(p), x5(p >> 5), x5(p >> 10),
                          static_cast<uint8_t>((p & 0x8000u) ? 255 : 0)};
    if (fmt == 2) return {x4(p), x4(p >> 4), x4(p >> 8), x4(p >> 12)};
    return {};
}
Color unpack32(uint32_t p) {
    return {static_cast<uint8_t>(p), static_cast<uint8_t>(p >> 8),
            static_cast<uint8_t>(p >> 16), static_cast<uint8_t>(p >> 24)};
}
uint32_t pack32(Color c) {
    return static_cast<uint32_t>(c.r) | (static_cast<uint32_t>(c.g) << 8) |
           (static_cast<uint32_t>(c.b) << 16) | (static_cast<uint32_t>(c.a) << 24);
}

Color read_color(const uint8_t* base, uint32_t off, uint32_t fmt) {
    if (fmt == 7) return unpack32(ld32(base + off));
    if (fmt >= 4 && fmt <= 6) return unpack16(ld16(base + off), fmt - 4);
    return {};
}
float sn8(uint8_t v) { return static_cast<float>(static_cast<int8_t>(v)) / 128.0f; }
float sn16(uint16_t v) { return static_cast<float>(static_cast<int16_t>(v)) / 32768.0f; }

Vec3 read_vec3(const uint8_t* p, uint32_t fmt) {
    if (fmt == 1) return {sn8(p[0]), sn8(p[1]), sn8(p[2])};
    if (fmt == 2) return {sn16(ld16(p)), sn16(ld16(p + 2)), sn16(ld16(p + 4))};
    if (fmt == 3) {
        Vec3 v;
        uint32_t a = ld32(p), b = ld32(p + 4), c = ld32(p + 8);
        v.x = std::bit_cast<float>(a);
        v.y = std::bit_cast<float>(b);
        v.z = std::bit_cast<float>(c);
        return v;
    }
    return {};
}

inline float dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec3 operator+(Vec3 a, Vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline Vec3 operator-(Vec3 a, Vec3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline Vec3 operator*(Vec3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }

Vec3 norm_zero(Vec3 v) {
    float l2 = dot(v, v);

    if (!std::isfinite(l2) || l2 <= 1.0e-30f) return {};
    return v * (1.0f / std::sqrt(l2));
}
Vec3 norm_001(Vec3 v) {
    float l2 = dot(v, v);
    if (!std::isfinite(l2) || l2 <= 1.0e-30f) return {0, 0, 1};
    return v * (1.0f / std::sqrt(l2));
}

Vec3 xf3(const float* m, Vec3 v) {
    return {m[0] * v.x + m[3] * v.y + m[6] * v.z + m[9],
            m[1] * v.x + m[4] * v.y + m[7] * v.z + m[10],
            m[2] * v.x + m[5] * v.y + m[8] * v.z + m[11]};
}
Vec3 xf3n(const float* m, Vec3 v) {
    return {m[0] * v.x + m[3] * v.y + m[6] * v.z,
            m[1] * v.x + m[4] * v.y + m[7] * v.z,
            m[2] * v.x + m[5] * v.y + m[8] * v.z};
}
Vec4 xf4(const std::array<float, 16>& m, Vec3 v) {
    return {m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12],
            m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13],
            m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14],
            m[3] * v.x + m[7] * v.y + m[11] * v.z + m[15]};
}

struct FColor { float r = 0, g = 0, b = 0, a = 0; };
FColor to_f(Color c) { return {c.r / 255.f, c.g / 255.f, c.b / 255.f, c.a / 255.f}; }
Color from_f(FColor c) {
    auto ch = [](float v) {
        return static_cast<uint8_t>(std::clamp(std::lround(v * 255.0f), 0l, 255l));
    };
    return {ch(c.r), ch(c.g), ch(c.b), ch(c.a)};
}
FColor rgb_cmd(uint32_t word, float alpha = 1.0f) {
    Color c = unpack32(data24(word) | 0xFF000000u);
    return {c.r / 255.f, c.g / 255.f, c.b / 255.f, alpha};
}
FColor mul(FColor x, FColor y, float s = 1.0f) {
    return {x.r * y.r * s, x.g * y.g * s, x.b * y.b * s, x.a * y.a * s};
}

struct Light {
    bool en = false;
    uint32_t comp = 0, type = 0;
    Vec3 vec{}, att{}, spot{};
    float cutoff = 0, expo = 0;
    FColor amb{}, dif{}, spec{};
};
struct Lighting {
    bool en = false;
    uint32_t update = 0;
    float alpha = 1.0f, expo = 0;
    FColor mat_amb{}, mat_dif{}, mat_spec{}, emis{}, g_amb{};
    Light lights[4];
};
float lpow(float v, float e) {
    if (e <= 0.0f) return 1.0f;
    return v > 0.0f ? std::pow(v, e) : v;
}
void add_rgb(FColor& d, FColor s) { d.r += s.r; d.g += s.g; d.b += s.b; }

Lighting prepare_lighting(bool has_color, const CommandWords& cmd) {
    Lighting s;
    s.en = (data24(cmd[0x17]) & 1u) != 0;
    if (!s.en) return s;
    s.update = data24(cmd[0x53]) & (has_color ? 7u : 0u);
    s.alpha = static_cast<float>(data24(cmd[0x58]) & 0xFFu) / 255.0f;
    s.mat_amb = rgb_cmd(cmd[0x55], s.alpha);
    s.mat_dif = rgb_cmd(cmd[0x56], s.alpha);
    s.mat_spec = rgb_cmd(cmd[0x57], s.alpha);
    s.emis = rgb_cmd(cmd[0x54], 0.0f);
    float aa = static_cast<float>(data24(cmd[0x5D]) & 0xFFu) / 255.0f;
    s.g_amb = rgb_cmd(cmd[0x5C], aa);
    float e = decode_float24(data24(cmd[0x5B]));
    s.expo = (!std::isfinite(e) || e < 0.0f) ? 0.0f : e;

    for (uint32_t l = 0; l < 4; ++l) {
        Light& q = s.lights[l];
        q.en = (data24(cmd[0x18 + l]) & 1u) != 0;
        if (!q.en) continue;
        uint32_t td = data24(cmd[0x5F + l]);
        q.comp = td & 3u;
        q.type = (td >> 8) & 3u;
        q.vec = {decode_float24(data24(cmd[0x63 + l * 3])),
                 decode_float24(data24(cmd[0x64 + l * 3])),
                 decode_float24(data24(cmd[0x65 + l * 3]))};
        if (q.type == 0) q.vec = norm_001(q.vec);
        if (q.type != 0) {
            q.att = {decode_float24(data24(cmd[0x7B + l * 3])),
                     decode_float24(data24(cmd[0x7C + l * 3])),
                     decode_float24(data24(cmd[0x7D + l * 3]))};
        }
        if (q.type >= 2) {
            q.spot = norm_001({decode_float24(data24(cmd[0x6F + l * 3])),
                               decode_float24(data24(cmd[0x70 + l * 3])),
                               decode_float24(data24(cmd[0x71 + l * 3]))});
            q.cutoff = decode_float24(data24(cmd[0x8B + l]));
            q.expo = decode_float24(data24(cmd[0x87 + l]));
        }
        q.amb = rgb_cmd(cmd[0x8F + l * 3]);
        q.dif = rgb_cmd(cmd[0x90 + l * 3]);
        q.spec = rgb_cmd(cmd[0x91 + l * 3]);
    }
    return s;
}

Color apply_lighting(Color input, Vec3 wpos, Vec3 wn, const Lighting& s) {
    if (!s.en) return input;
    FColor vtx = to_f(input);
    FColor ma = (s.update & 1u) ? vtx : s.mat_amb;
    FColor md = (s.update & 2u) ? vtx : s.mat_dif;
    FColor ms = (s.update & 4u) ? vtx : s.mat_spec;
    FColor res = s.emis;
    FColor ba = mul(ma, s.g_amb);
    add_rgb(res, ba);
    res.a = ba.a;
    wn = norm_001(wn);
    for (const Light& q : s.lights) {
        if (!q.en) continue;
        Vec3 lv = q.vec;
        float att = 1.0f;
        if (q.type != 0) {
            lv = lv - wpos;
            float d2 = dot(lv, lv);
            float d = (std::isfinite(d2) && d2 > 0.0f) ? std::sqrt(d2) : 0.0f;
            lv = norm_001(lv);
            float den = q.att.x + q.att.y * d + q.att.z * d * d;
            att = std::clamp(den > 0.0f ? 1.0f / den : 0.0f, 0.0f, 1.0f);
        }
        if (q.type >= 2) {
            float sp = dot(q.spot, lv);
            if (!std::isfinite(sp)) sp = 0.0f;
            float f = sp >= q.cutoff ? std::max(0.0f, lpow(sp, q.expo)) : 0.0f;
            att *= f;
        }
        add_rgb(res, mul(q.amb, ma, att));
        float df = dot(lv, wn);
        if (q.comp == 2) df = lpow(df, s.expo);
        if (df > 0.0f) add_rgb(res, mul(q.dif, md, att * df));
        if (q.comp == 1 && df >= 0.0f) {
            Vec3 hv = norm_001(lv + Vec3{0.0f, 0.0f, 1.0f});
            float sf = lpow(dot(hv, wn), s.expo);
            if (sf > 0.0f) add_rgb(res, mul(q.spec, ms, att * sf));
        }
    }
    return from_f(res);
}

std::array<float, 12> skin_matrix(const uint8_t* b, const VertexLayout& ly,
                                  const TransformState& tf) {
    std::array<float, 12> m{};
    if (ly.weight_type == 0) {
        m[0] = m[4] = m[8] = 1.0f;
        return m;
    }
    for (uint32_t i = 0; i < ly.weight_count && i < 8; ++i) {
        float w = 0;
        if (ly.weight_type == 1) w = b[ly.weight_offset + i] * (1.0f / 128.0f);
        else if (ly.weight_type == 2) w = ld16(b + ly.weight_offset + i * 2) * (1.0f / 32768.0f);
        else w = std::bit_cast<float>(ld32(b + ly.weight_offset + i * 4));
        if (w == 0.0f) continue;
        for (int k = 0; k < 12; ++k) m[k] += tf.bones[i][k] * w;
    }
    return m;
}
void read_texcoord(const uint8_t* p, uint32_t fmt, bool through, float& u, float& v) {
    if (fmt == 1) {
        u = p[0];
        v = p[1];
        if (!through) { u /= 128.0f; v /= 128.0f; }
    } else if (fmt == 2) {
        u = ld16(p);
        v = ld16(p + 2);
        if (!through) { u /= 32768.0f; v /= 32768.0f; }
    } else if (fmt == 3) {
        uint32_t a = ld32(p), c = ld32(p + 4);
        u = std::bit_cast<float>(a);
        v = std::bit_cast<float>(c);
    } else {
        u = v = 0;
    }
}
Color mat_ambient(const CommandWords& cmd) {
    uint32_t rgb = data24(cmd[0x55]);
    return {static_cast<uint8_t>(rgb), static_cast<uint8_t>(rgb >> 8),
            static_cast<uint8_t>(rgb >> 16), static_cast<uint8_t>(data24(cmd[0x58]))};
}

} // namespace

void reset_transform_state(TransformState& s) {
    s = TransformState{};
    for (auto& m : s.bones) m[0] = m[4] = m[8] = 1.0f;
    s.world[0] = s.world[4] = s.world[8] = 1.0f;
    s.view[0] = s.view[4] = s.view[8] = 1.0f;
    s.texture[0] = s.texture[4] = s.texture[8] = 1.0f;
    s.projection[0] = s.projection[5] = s.projection[10] = s.projection[15] = 1.0f;
    s.morph_weights[0] = 1.0f;
}

bool update_transform_state(TransformState& s, uint32_t c, uint32_t d) {
    switch (c) {
    case 0x2A: s.bone_cursor = d & 0x7Fu; return true;
    case 0x2B: {
        uint32_t i = s.bone_cursor & 0x7Fu;
        if (i < 96) s.bones[i / 12][i % 12] = decode_float24(d);
        s.bone_cursor = (i + 1u) & 0x7Fu;
        return true;
    }
    case 0x2C: case 0x2D: case 0x2E: case 0x2F:
    case 0x30: case 0x31: case 0x32: case 0x33:
        s.morph_weights[c - 0x2C] = decode_float24(d);
        return true;
    case 0x3A: s.world_cursor = d & 0xFu; return true;
    case 0x3B: {
        uint32_t i = s.world_cursor & 0xFu;
        if (i < 12) s.world[i] = decode_float24(d);
        s.world_cursor = (i + 1u) & 0xFu;
        return true;
    }
    case 0x3C: s.view_cursor = d & 0xFu; return true;
    case 0x3D: {
        uint32_t i = s.view_cursor & 0xFu;
        if (i < 12) s.view[i] = decode_float24(d);
        s.view_cursor = (i + 1u) & 0xFu;
        return true;
    }
    case 0x3E: s.projection_cursor = d & 0xFu; return true;
    case 0x3F: {
        uint32_t i = s.projection_cursor & 0xFu;
        s.projection[i] = decode_float24(d);
        s.projection_cursor = (i + 1u) & 0xFu;
        return true;
    }
    case 0x40: s.texture_cursor = d & 0xFu; return true;
    case 0x41: {
        uint32_t i = s.texture_cursor & 0xFu;
        if (i < 12) s.texture[i] = decode_float24(d);
        s.texture_cursor = (i + 1u) & 0xFu;
        return true;
    }
    default: return false;
    }
}

bool build_vertex_layout(uint32_t type, VertexLayout& ly, std::string* err) {
    static const uint32_t tc_size[4] = {0, 2, 4, 8};
    static const uint32_t tc_al[4] = {1, 1, 2, 4};
    static const uint32_t col_size[8] = {0, 0, 0, 0, 2, 2, 2, 4};
    static const uint32_t col_al[8] = {1, 1, 1, 1, 2, 2, 2, 4};
    static const uint32_t v3_size[4] = {0, 3, 6, 12};
    static const uint32_t v3_al[4] = {1, 1, 2, 4};
    static const uint32_t w_size[4] = {0, 1, 2, 4};
    static const uint32_t w_al[4] = {1, 1, 2, 4};
    ly = {};
    ly.type = type;
    ly.tc_type = type & 3u;
    ly.color_type = (type >> 2) & 7u;
    ly.normal_type = (type >> 5) & 3u;
    ly.position_type = (type >> 7) & 3u;
    ly.weight_type = (type >> 9) & 3u;
    ly.index_type = (type >> 11) & 3u;
    ly.weight_count = ((type >> 14) & 7u) + 1u;
    ly.morph_count = ((type >> 18) & 7u) + 1u;
    ly.through = (type >> 23) & 1u;
    if (ly.position_type == 0) {
        if (err) *err = "no position format";
        return false;
    }
    uint32_t off = 0;
    if (ly.weight_type) {
        off = (off + w_al[ly.weight_type] - 1) & ~(w_al[ly.weight_type] - 1);
        ly.weight_offset = off;
        off += w_size[ly.weight_type] * ly.weight_count;
    }
    off = (off + tc_al[ly.tc_type] - 1) & ~(tc_al[ly.tc_type] - 1);
    ly.tc_offset = off;
    off += tc_size[ly.tc_type];
    off = (off + col_al[ly.color_type] - 1) & ~(col_al[ly.color_type] - 1);
    ly.color_offset = off;
    off += col_size[ly.color_type];
    off = (off + v3_al[ly.normal_type] - 1) & ~(v3_al[ly.normal_type] - 1);
    ly.normal_offset = off;
    off += v3_size[ly.normal_type];
    off = (off + v3_al[ly.position_type] - 1) & ~(v3_al[ly.position_type] - 1);
    ly.position_offset = off;
    off += v3_size[ly.position_type];
    uint32_t al = std::max(std::max(tc_al[ly.tc_type], col_al[ly.color_type]),
                           std::max(v3_al[ly.normal_type], v3_al[ly.position_type]));
    al = std::max(al, w_al[ly.weight_type]);
    ly.one_size = (off + al - 1) & ~(al - 1);
    ly.stride = ly.one_size * ly.morph_count;
    if (!ly.stride) {
        if (err) *err = "zero stride";
        return false;
    }
    return true;
}

bool process_vertex(const GuestView& guest, uint32_t addr, const VertexLayout& ly,
                    const CommandWords& cmd, const TransformState& tf,
                    ProcessedVertex& out, std::string* err) {
    const uint8_t* base = guest.ptr(addr, ly.stride);
    if (base == nullptr) {
        if (err) *err = "vertex out of range";
        return false;
    }
    out = ProcessedVertex{};
    out.through = ly.through;
    float u = 0.0f, v = 0.0f;
    if (ly.tc_type != 0) {
        if (ly.through || ly.morph_count == 1) {
            read_texcoord(base + ly.tc_offset, ly.tc_type, ly.through, u, v);
        } else {
            for (uint32_t m = 0; m < ly.morph_count && m < 8; ++m) {
                float mu = 0.0f, mv = 0.0f;
                read_texcoord(base + m * ly.one_size + ly.tc_offset, ly.tc_type, false, mu, mv);
                u += mu * tf.morph_weights[m];
                v += mv * tf.morph_weights[m];
            }
        }
    }
    Color col = {};
    if (ly.color_type < 4) {
        col = mat_ambient(cmd);
    } else if (ly.morph_count == 1) {
        col = read_color(base, ly.color_offset, ly.color_type);
    } else {
        float r = 0, g = 0, b = 0, a = 0;
        for (uint32_t m = 0; m < ly.morph_count && m < 8; ++m) {
            Color mc = read_color(base + m * ly.one_size, ly.color_offset, ly.color_type);
            float w = tf.morph_weights[m];
            r += mc.r * w; g += mc.g * w; b += mc.b * w; a += mc.a * w;
        }
        col = {static_cast<uint8_t>(std::clamp(r, 0.0f, 255.0f)),
               static_cast<uint8_t>(std::clamp(g, 0.0f, 255.0f)),
               static_cast<uint8_t>(std::clamp(b, 0.0f, 255.0f)),
               static_cast<uint8_t>(std::clamp(a, 0.0f, 255.0f))};
    }
    out.rgba = pack32(col);

    if (ly.through) {
        const uint32_t sz = data24(cmd[0xB8]);
        const float tw = static_cast<float>(1u << (sz & 15u));
        const float th = static_cast<float>(1u << ((sz >> 8) & 15u));
        out.u = u / tw;
        out.v = v / th;
        const uint8_t* p = base + ly.position_offset;
        switch (ly.position_type) {
        case 1:
            out.x = static_cast<float>(static_cast<int8_t>(p[0]));
            out.y = static_cast<float>(static_cast<int8_t>(p[1]));
            out.z = static_cast<float>(p[2]);
            break;
        case 2:
            out.x = static_cast<float>(static_cast<int16_t>(ld16(p)));
            out.y = static_cast<float>(static_cast<int16_t>(ld16(p + 2)));
            out.z = static_cast<float>(ld16(p + 4));
            break;
        default:
            out.x = std::bit_cast<float>(ld32(p));
            out.y = std::bit_cast<float>(ld32(p + 4));
            out.z = std::clamp(std::bit_cast<float>(ld32(p + 8)), 0.0f, 65535.0f);
            break;
        }
        return true;
    }

    uint32_t uvgen = data24(cmd[0xC0]) & 3u;
    if (uvgen == 3u) uvgen = 0u;
    const uint32_t uvsrc = (data24(cmd[0xC0]) >> 8) & 3u;
    const bool lighting = (data24(cmd[0x17]) & 1u) != 0;
    const bool model_normal_needed = lighting || uvgen == 2u || (uvgen == 1u && uvsrc >= 2u);
    const bool world_normal_needed = lighting || uvgen == 2u;

    Vec3 mpos{};
    Vec3 mnrm{0.0f, 0.0f, 1.0f};
    const bool read_nrm = model_normal_needed && ly.normal_type != 0;
    if (ly.morph_count == 1) {
        mpos = read_vec3(base + ly.position_offset, ly.position_type);
        if (read_nrm) mnrm = read_vec3(base + ly.normal_offset, ly.normal_type);
    } else {
        if (read_nrm) mnrm = {};
        for (uint32_t m = 0; m < ly.morph_count && m < 8; ++m) {
            const uint8_t* mb = base + m * ly.one_size;
            const float w = tf.morph_weights[m];
            mpos = mpos + read_vec3(mb + ly.position_offset, ly.position_type) * w;
            if (read_nrm) mnrm = mnrm + read_vec3(mb + ly.normal_offset, ly.normal_type) * w;
        }
    }
    if (ly.weight_type != 0) {
        const std::array<float, 12> skin = skin_matrix(base, ly, tf);
        mpos = xf3(skin.data(), mpos);
        if (model_normal_needed) mnrm = xf3n(skin.data(), mnrm);
    }

    const Vec3 wpos = xf3(tf.world.data(), mpos);
    Vec3 wnrm{0.0f, 0.0f, 1.0f};
    if (world_normal_needed) {
        wnrm = xf3n(tf.world.data(), mnrm);
        if (data24(cmd[0x51]) & 1u) wnrm = wnrm * -1.0f;
        wnrm = norm_001(wnrm);
        if (lighting) {
            out.rgba = pack32(apply_lighting(col, wpos, wnrm, prepare_lighting(ly.color_type >= 4, cmd)));
        }
    }

    const Vec3 view = xf3(tf.view.data(), wpos);
    if (data24(cmd[0x1F]) & 1u) {
        const float f = (view.z + decode_float24(data24(cmd[0xCD]))) * decode_float24(data24(cmd[0xCE]));
        out.fog = std::isfinite(f) ? std::clamp(f, 0.0f, 1.0f) : 1.0f;
    }
    const Vec4 clip = xf4(tf.projection, view);
    out.x = clip.x;
    out.y = clip.y;
    out.z = clip.z;
    out.w = clip.w;

    // Texture coordinates stay normalized (1.0 = texture width/height).
    if (uvgen == 1u) {
        Vec3 src{};
        switch (uvsrc) {
        case 0: src = mpos; break;
        case 1: src = {u, v, 0.0f}; break;
        case 2: src = norm_zero(mnrm); break;
        default: src = mnrm; break;
        }
        const Vec3 stq = xf3(tf.texture.data(), src);
        out.u = stq.x;
        out.v = stq.y;
        out.q = stq.z;
    } else if (uvgen == 2u) {
        const uint32_t shade = data24(cmd[0xC1]);
        auto lvec = [&](uint32_t l) {
            return norm_001({decode_float24(data24(cmd[0x63 + l * 3])),
                             decode_float24(data24(cmd[0x64 + l * 3])),
                             decode_float24(data24(cmd[0x65 + l * 3]))});
        };
        out.u = (dot(lvec(shade & 3u), wnrm) + 1.0f) * 0.5f;
        out.v = (dot(lvec((shade >> 8) & 3u), wnrm) + 1.0f) * 0.5f;
    } else {
        out.u = u * decode_float24(data24(cmd[0x48])) + decode_float24(data24(cmd[0x4A]));
        out.v = v * decode_float24(data24(cmd[0x49])) + decode_float24(data24(cmd[0x4B]));
    }
    return true;
}

void apply_viewport(const ProcessedVertex& in, const CommandWords& cmd, Vertex& out) {
    out.rgba = in.rgba;
    out.u = in.u;
    out.v = in.v;
    out.q = in.q;
    out.fog = in.fog;
    constexpr float kHalfW = 240.0f, kHalfH = 136.0f, kDepth = 65535.0f;
    if (in.through) {
        // Through coordinates are drawing-space pixels; OFFSETX/Y do not apply.
        out.x = in.x / kHalfW - 1.0f;
        out.y = in.y / kHalfH - 1.0f;
        out.z = in.z / kDepth;
        out.w = 1.0f;
        return;
    }
    // screen = clip/w * scale + centre - offset; kept homogeneous (multiplied
    // by w) so the GPU still clips and interpolates perspective-correctly.
    const float sx = decode_float24(data24(cmd[0x42])), cx = decode_float24(data24(cmd[0x45]));
    const float sy = decode_float24(data24(cmd[0x43])), cy = decode_float24(data24(cmd[0x46]));
    const float sz = decode_float24(data24(cmd[0x44])), cz = decode_float24(data24(cmd[0x47]));
    const float ox = static_cast<float>(data24(cmd[0x4C]) & 0xFFFFu) / 16.0f;
    const float oy = static_cast<float>(data24(cmd[0x4D]) & 0xFFFFu) / 16.0f;
    out.x = (in.x * sx + (cx - ox) * in.w) / kHalfW - in.w;
    out.y = (in.y * sy + (cy - oy) * in.w) / kHalfH - in.w;
    out.z = (in.z * sz + cz * in.w) / kDepth;
    out.w = in.w;
}

} // namespace gt::ge
