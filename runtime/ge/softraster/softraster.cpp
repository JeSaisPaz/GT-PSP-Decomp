// GT GE software renderer (Exact mode, default renderer). MIT licensed; own code.
#include "ge/softraster/softraster.hpp"

#include "ge/gemath.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <bit>
#include <cmath>
#include <cstdio>
#include <condition_variable>
#include <cstring>
#include <mutex>
#include <optional>
#include <thread>
#if defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
#include <emmintrin.h>
#define GT_SOFTRASTER_SSE2 1
#endif

namespace gt::ge {
namespace {

#if defined(_MSC_VER)
#define GT_FORCEINLINE __forceinline
#elif defined(__GNUC__) || defined(__clang__)
#define GT_FORCEINLINE inline __attribute__((always_inline))
#else
#define GT_FORCEINLINE inline
#endif
constexpr float kLogicalW = 480.0f;
constexpr float kLogicalH = 272.0f;
constexpr float kMinW = 1e-5f;

int clamp255(int v) { return v < 0 ? 0 : (v > 255 ? 255 : v); }
int to8(float v) { return clamp255(static_cast<int>(std::lround(v))); }
uint32_t ch(uint32_t c, int i) { return (c >> (8 * i)) & 0xFFu; }
uint32_t pack(int r, int g, int b, int a) {
    return static_cast<uint32_t>(clamp255(r)) | (static_cast<uint32_t>(clamp255(g)) << 8) |
           (static_cast<uint32_t>(clamp255(b)) << 16) | (static_cast<uint32_t>(clamp255(a)) << 24);
}
// Exact per-channel 4-bit interpolation: (a*(16-w) + b*w) >> 4 per byte.
GT_FORCEINLINE uint32_t lerp4_16(uint32_t a, uint32_t b, int w) {
#ifdef GT_SOFTRASTER_SSE2
    const __m128i va = _mm_unpacklo_epi8(_mm_cvtsi32_si128(static_cast<int>(a)), _mm_setzero_si128());
    const __m128i vb = _mm_unpacklo_epi8(_mm_cvtsi32_si128(static_cast<int>(b)), _mm_setzero_si128());
    const __m128i w0 = _mm_set1_epi16(static_cast<short>(16 - w));
    const __m128i w1 = _mm_set1_epi16(static_cast<short>(w));
    __m128i s = _mm_add_epi16(_mm_mullo_epi16(va, w0), _mm_mullo_epi16(vb, w1));
    s = _mm_srli_epi16(s, 4);
    return static_cast<uint32_t>(_mm_cvtsi128_si32(_mm_packus_epi16(s, s)));
#else
    uint32_t out = 0;
    for (int i = 0; i < 4; ++i)
        out |= static_cast<uint32_t>(((static_cast<int>(ch(a, i)) * (16 - w) +
                                       static_cast<int>(ch(b, i)) * w) >> 4) & 0xFF) << (8 * i);
    return out;
#endif
}
GT_FORCEINLINE uint32_t bilinear4(uint32_t c00, uint32_t c10, uint32_t c01, uint32_t c11, int fu, int fv) {
    return lerp4_16(lerp4_16(c00, c10, fu), lerp4_16(c01, c11, fu), fv);
}
uint32_t bpp(PixelFormat f) { return f == PixelFormat::Rgba8888 ? 4u : 2u; }

// GE compare: 0 never, 1 always, 2 ==, 3 !=, 4 <, 5 <=, 6 >, 7 >= (a OP b).
GT_FORCEINLINE bool compare(uint8_t func, int a, int b) {
    switch (func & 7u) {
    case 0: return false;
    case 1: return true;
    case 2: return a == b;
    case 3: return a != b;
    case 4: return a < b;
    case 5: return a <= b;
    case 6: return a > b;
    default: return a >= b;
    }
}

uint32_t canonical(uint32_t addr) {
    addr &= 0x1FFFFFFFu;
    return addr < 0x04000000u ? addr | 0x04000000u : addr;  // raw VRAM offsets
}

Vertex lerp(const Vertex& a, const Vertex& b, float t) {
    Vertex o;
    o.x = a.x + (b.x - a.x) * t;
    o.y = a.y + (b.y - a.y) * t;
    o.z = a.z + (b.z - a.z) * t;
    o.w = a.w + (b.w - a.w) * t;
    o.u = a.u + (b.u - a.u) * t;
    o.v = a.v + (b.v - a.v) * t;
    o.q = a.q + (b.q - a.q) * t;
    o.fog = a.fog + (b.fog - a.fog) * t;
    o.rgba = 0;
    for (int i = 0; i < 4; ++i) {
        const float c = static_cast<float>(ch(a.rgba, i)) + (static_cast<float>(ch(b.rgba, i)) - static_cast<float>(ch(a.rgba, i))) * t;
        o.rgba |= static_cast<uint32_t>(to8(c)) << (8 * i);
    }
    return o;
}

GT_FORCEINLINE int blend_term(int c, int f) {
    return f >= 0 ? ((2 * c + 1) * (2 * f + 1)) >> 10 : -(((2 * c + 1) * (2 * -f + 1)) >> 10);
}

// floor(a / b) for b > 0.
GT_FORCEINLINE int64_t floor_div(int64_t a, int64_t b) {
    const int64_t q = a / b;
    return q - (a % b < 0);
}

int logic(uint8_t op, int s, int d) {
    switch (op & 15u) {
    case 0: return 0;
    case 1: return s & d;
    case 2: return s & ~d;
    case 3: return s;
    case 4: return ~s & d;
    case 5: return d;
    case 6: return s ^ d;
    case 7: return s | d;
    case 8: return ~(s | d);
    case 9: return ~(s ^ d);
    case 10: return ~d;
    case 11: return s | ~d;
    case 12: return ~s;
    case 13: return ~s | d;
    case 14: return ~(s & d);
    default: return 0xFF;
    }
}

// ---- GE integer planes (Library 20261216T163000Z); arithmetic in ge/gemath. ----
using detail::Edge;
using detail::Plane;
using detail::UvPlane;

// Anchor vertex for plane bases: leftmost (ties: upper), or rightmost for
// right-anchored triangles (long edge on the left, not flat).
int plane_anchor(const int32_t X[3], const int32_t Y[3]) {
    int idx[3] = {0, 1, 2};
    std::sort(idx, idx + 3, [&](int a, int b) { return Y[a] < Y[b] || (Y[a] == Y[b] && X[a] < X[b]); });
    const int top = idx[0], mid = idx[1], bot = idx[2];
    const int64_t cross = static_cast<int64_t>(X[bot] - X[top]) * (Y[mid] - Y[top]) -
                          static_cast<int64_t>(Y[bot] - Y[top]) * (X[mid] - X[top]);
    const bool flat = Y[top] == Y[mid] || Y[mid] == Y[bot];
    const bool right = cross > 0 && !flat;
    int a = 0;
    for (int k = 1; k < 3; ++k) {
        const bool better = right ? (X[k] > X[a] || (X[k] == X[a] && Y[k] < Y[a]))
                                  : (X[k] < X[a] || (X[k] == X[a] && Y[k] < Y[a]));
        if (better) a = k;
    }
    return a;
}

struct PlaneBasis {
    int64_t det = 0;
    int64_t inv = 0;
    int e = 0;
    int64_t sign = 1;
};
PlaneBasis plane_basis(const int32_t X[3], const int32_t Y[3]) {
    PlaneBasis b;
    b.det = static_cast<int64_t>(X[1] - X[0]) * (Y[2] - Y[0]) - static_cast<int64_t>(X[2] - X[0]) * (Y[1] - Y[0]);
    if (b.det != 0) {
        b.inv = ge_setup_recip(static_cast<uint64_t>(b.det < 0 ? -b.det : b.det), b.e);
        b.sign = b.det < 0 ? -1 : 1;
    }
    return b;
}
Plane compute_plane(const int32_t X[3], const int32_t Y[3], const int64_t V[3], int anchor,
                    const PlaneBasis& b) {
    Plane p;
    if (V[0] == V[1] && V[1] == V[2]) {
        p.base = V[0] * 16384;
        return p;
    }
    if (b.det == 0) {
        p.base = V[0] * 16384;
        return p;
    }
    const int64_t nx = (V[1] - V[0]) * (Y[2] - Y[0]) - (V[2] - V[0]) * (Y[1] - Y[0]);
    const int64_t ny = (V[2] - V[0]) * (X[1] - X[0]) - (V[1] - V[0]) * (X[2] - X[0]);
    p.kx = (b.sign * nx * b.inv) >> (b.e + 2);
    p.ky = (b.sign * ny * b.inv) >> (b.e + 2);
    p.base = V[anchor] * 16384 - p.kx * X[anchor] - p.ky * Y[anchor];
    return p;
}

inline int ilogb_fast(double v) {
    uint64_t b;
    std::memcpy(&b, &v, 8);
    const uint64_t e = (b >> 52) & 0x7FFu;
    if (e > 0 && e < 0x7FFu) return static_cast<int>(e) - 1023;
    return std::ilogb(v);
}
inline double pow2_double(int e) {
    if (e >= -1022 && e <= 1022) {
        const uint64_t b = static_cast<uint64_t>(e + 1023) << 52;
        double d;
        std::memcpy(&d, &b, 8);
        return d;
    }
    return std::ldexp(1.0, e);
}

UvPlane uv_plane(const int32_t X[3], const int32_t Y[3], const double v[3], int anchor,
                 const PlaneBasis& b) {
    UvPlane u;
    int e = INT32_MIN;
    for (int k = 0; k < 3; ++k)
        if (v[k] != 0.0) e = std::max(e, ilogb_fast(v[k]));
    u.shift = e == INT32_MIN ? 0 : 14 - e;
    const bool fast = u.shift >= -1022 && u.shift <= 1022;
    u.mult = fast ? pow2_double(-u.shift) : 0.0;
    const double scale = fast ? pow2_double(u.shift) : 0.0;
    int64_t V[3];
    for (int k = 0; k < 3; ++k)
        V[k] = fast ? static_cast<int64_t>(v[k] * scale) : static_cast<int64_t>(std::ldexp(v[k], u.shift));
    u.plane = compute_plane(X, Y, V, anchor, b);
    return u;
}

uint8_t fog_factor8(float f) {  // min(floor(256 f), 255), 0 for negative
    if (!(f > 0.0f)) return 0;
    return static_cast<uint8_t>(std::min(std::floor(256.0f * f), 255.0f));
}

// SharedShift plane evaluated from an incrementally-stepped raw sum (raw has
// the plane's kx*px + ky*py terms; the old Plane::at shifted it by 14).
inline double plane_shifted(const UvPlane& p, int64_t raw) {
    const double v = static_cast<double>(raw >> 14);
    return p.mult != 0.0 ? v * p.mult : std::ldexp(v, -p.shift);
}

// GE texture LOD helpers (Library 20261216T162311Z): GELog16 is exponent
// plus top 4 mantissa bits in 1/16-level units; auto gradient is the larger
// s/t plane slope in texels per pixel.
int gelog16(float f) {
    const uint32_t b = std::bit_cast<uint32_t>(f);
    return static_cast<int>((b >> 19) & 0xFFFu) - 127 * 16;
}
double uv_plane_grad(const UvPlane& p, uint32_t size) {
    const double k = std::max(std::abs(static_cast<double>(p.plane.kx)),
                              std::abs(static_cast<double>(p.plane.ky)));
    return k * 16.0 / (16384.0 * std::ldexp(1.0, p.shift)) * static_cast<double>(size);
}

// Per-pixel UV from the s/t/q planes. q_const/r_const are precomputed when the
// q plane is constant (sprites/through mode), avoiding a reciprocal per pixel.
inline void plane_uv_raw(const UvPlane& sp, const UvPlane& tp, const UvPlane& qp,
                         int64_t sraw, int64_t traw, int64_t qraw, bool q_const,
                         bool q_pos, double r_const, float& u, float& v) {
    double r;
    if (q_const) {
        if (!q_pos) {
            u = v = 1.0f - 1.0f / 65536.0f;
            return;
        }
        r = r_const;
    } else {
        const float qp_f = f24(static_cast<float>(plane_shifted(qp, qraw)));
        if (!(qp_f > 0.0f)) {
            u = v = 1.0f - 1.0f / 65536.0f;
            return;
        }
        r = ge_recip(qp_f);
    }
    const double sd = plane_shifted(sp, sraw);
    const double td = plane_shifted(tp, traw);
    u = uv_product(static_cast<double>(f24(static_cast<float>(sd))) * r);
    v = uv_product(static_cast<double>(f24(static_cast<float>(td))) * r);
}

// ---- Near-plane clipping (PSP GE rule: clip space z >= -w) -----------------
// Hardware clips before the viewport transform with float24/GE arithmetic
// (documented by PPSSPP's GE vertex-pipeline probes), then discards triangles
// whose screen XY (12.4, before OFFSET) lies outside the 0..4096 guard band.
template <class T>
void fill_row(uint8_t* p, T value, size_t n) {
    for (size_t i = 0; i < n; ++i) std::memcpy(p + i * sizeof(T), &value, sizeof(T));
}

struct ClipV {
    float x = 0.0f, y = 0.0f, z = 0.0f, w = 1.0f;
    float u = 0.0f, v = 0.0f;
    uint32_t rgba = 0xFFFFFFFFu;
    uint8_t fog8 = 255;
};

inline float clip_plane_d(const ClipV& v) { return ge_add(f24(v.z), f24(v.w)); }
inline float ge_mul24(float a, float b) { return product_to_f24(static_cast<double>(f24(a)) * f24(b)); }

int64_t sat_i64(float v) {
    if (!(v == v)) return INT64_MIN;
    if (v >= 9223372036854775807.0f) return INT64_MAX;
    if (v <= -9223372036854775808.0f) return INT64_MIN;
    return static_cast<int64_t>(v);
}

// GE viewport transform of one clip-space component (float24 arithmetic).
float ge_viewport_scaled(float clip, float w, float scale, float centre) {
    const float rw = ge_recip(f24(w));
    const float ndc = product_to_f24(static_cast<double>(f24(clip)) * rw);
    return ge_add(product_to_f24(static_cast<double>(ndc) * scale), f24(centre));
}

ClipV clip_lerp(const ClipV& in, const ClipV& out, float dIn, float dOut) {
    const float den = f24(ge_add(f24(dIn), -f24(dOut)));
    const float t = product_to_f24(static_cast<double>(f24(dIn)) * ge_recip(den));
    auto mix = [&](float a, float b) {
        const float delta = ge_add(f24(b), -f24(a));
        return ge_add(ge_mul24(t, delta), f24(a));
    };
    ClipV r;
    r.x = mix(in.x, out.x);
    r.y = mix(in.y, out.y);
    r.z = mix(in.z, out.z);
    r.w = mix(in.w, out.w);
    r.u = mix(in.u, out.u);
    r.v = mix(in.v, out.v);
    const int t8 = std::clamp(static_cast<int>(std::lround(256.0 * static_cast<double>(t))), 0, 256);
    auto mix8 = [t8](int a, int b) { return (a * (256 - t8) + b * t8) >> 8; };
    uint32_t c = 0;
    for (int i = 0; i < 4; ++i)
        c |= static_cast<uint32_t>(mix8(static_cast<int>(ch(in.rgba, i)), static_cast<int>(ch(out.rgba, i))) & 0xFF)
             << (8 * i);
    r.rgba = c;
    r.fog8 = static_cast<uint8_t>(mix8(in.fog8, out.fog8) & 0xFF);
    return r;
}

} // namespace
} // namespace gt::ge

#include "ge/softraster/span_avx2.hpp"

namespace gt::ge {

// Resolves a surface's mapping once; the fast path is a plain pointer offset
// and falls back to guest_.ptr at the edge of the mapping (same null result).
void SoftRaster::Surface::init(const GuestView& g, uint32_t a, uint32_t st, uint32_t b, bool depth_swizzle) {
    guest = &g;
    addr = a & 0x1FFFFFFFu;
    stride = st;
    bytes = b;
    swizzled = depth_swizzle && b == 2u && st == 512u && addr >= 0x04000000u && addr < 0x04800000u &&
               (addr - 0x04000000u) < g.vram_size;
    base = g.ptr(addr, b);
    avail = 0;
    if (base == nullptr) return;
    if (addr >= 0x08000000u && addr < 0x08000000u + g.ram_size) {
        const uint32_t off = addr - 0x08000000u;
        avail = static_cast<uint32_t>(
            std::min<uint64_t>(g.ram_size - off, static_cast<uint64_t>(0x20000000u) - addr));
    } else if (addr >= 0x04000000u && addr < 0x04800000u && (addr - 0x04000000u) < g.vram_size) {
        const uint32_t off = (addr - 0x04000000u) & (g.vram_size - 1u);
        avail = static_cast<uint32_t>(
            std::min<uint64_t>(g.vram_size - off, static_cast<uint64_t>(0x04800000u) - addr));
    }
}

void SoftRaster::set_state(const GeState& state) {
    state_ = state;
    ctx_valid_ = false;
}

void SoftRaster::set_texture_level(const GeState& state) {
    state_.tex_level_word = state.tex_level_word;
    state_.tex_lod_bias = state.tex_lod_bias;
}

void SoftRaster::begin_frame(uint32_t fb_addr, uint32_t fb_stride, PixelFormat format) {
    flush_pending();
    fb_addr_ = canonical(fb_addr);
    fb_stride_ = fb_stride ? fb_stride : 512;
    fb_format_ = format;
    ctx_valid_ = false;
}

void SoftRaster::end_frame() { flush_pending(); }

SoftRaster::DrawCtx SoftRaster::make_ctx() const {
    DrawCtx c;
    c.state = state_;
    c.fb.init(guest_, fb_addr_, fb_stride_, bpp(fb_format_));
    const uint32_t dstride = state_.depth_stride ? state_.depth_stride : fb_stride_;
    c.depth.init(guest_, canonical(state_.depth_addr), dstride, 2u, true);
    c.zmin = std::lround(state_.depth_range_min * 65535.0f);
    c.zmax = std::lround(state_.depth_range_max * 65535.0f);
    if (state_.texture_enable && state_.texture != kNoTexture) {
        auto it = textures_.find(state_.texture);
        if (it != textures_.end() && it->second && it->second->width && it->second->height) {
            c.tex_owner = it->second;
            const Texture& t = *it->second;
            c.tex = &t;
            c.tex_w = t.width;
            c.tex_h = t.height;
            c.cu = state_.tex_wrap_u != 0;
            c.cv = state_.tex_wrap_v != 0;
            c.wrap_mask_u = (t.width - 1u) & 511u;
            c.wrap_mask_v = (t.height - 1u) & 511u;
            c.clamp_max_u = std::min(t.width, 512u) - 1u;
            c.clamp_max_v = std::min(t.height, 512u) - 1u;
            c.min_linear = (state_.tex_filter_word & 1u) != 0;
            c.mag_linear = ((state_.tex_filter_word >> 8) & 1u) != 0;
            c.mip_linear = (state_.tex_filter_word & 2u) != 0;
            const bool mip_enable = (state_.tex_filter_word & 4u) != 0;
            const uint32_t avail = t.level_count > 0 ? t.level_count - 1u : 0u;
            c.max_level = (mip_enable && state_.tex_max_level && avail)
                              ? std::min<uint32_t>(state_.tex_max_level, avail)
                              : 0u;
            for (uint32_t lv = 0; lv < t.level_count && lv < 8; ++lv) {
                const auto& L = t.levels[lv];
                auto& ts = c.tex_samples[lv];
                ts.tex = t.texels.data() + L.offset;
                ts.w = L.width;
                ts.h = L.height;
                ts.masku = (L.width - 1u) & 511u;
                ts.maskv = (L.height - 1u) & 511u;
                ts.maxu = std::min(L.width, 512u) - 1u;
                ts.maxv = std::min(L.height, 512u) - 1u;
            }
        }
    }
    const bool fast_blend = !state_.blend_enable ||
                            (state_.blend_equation == 0 &&
                             ((state_.blend_src == 2 && state_.blend_dst == 3) ||
                              (state_.blend_src == 6 && state_.blend_dst == 7) ||
                              (state_.blend_src == 2 && state_.blend_dst == 10) ||
                              (state_.blend_src == 10 && state_.blend_dst == 3)));
    const bool fast_tex = c.tex == nullptr || state_.tex_func == 0;
    c.fast_tex0 = fast_tex && fast_blend &&
                  !state_.color_test_enable && !state_.stencil_test_enable && !state_.clear_mode &&
                  !state_.logic_op_enable && state_.mask_rgb == 0 && state_.mask_alpha == 0 &&
                  (fb_format_ == PixelFormat::Rgba5551 || fb_format_ == PixelFormat::Rgba8888);
    if (c.fast_tex0) c.span = make_span(c);
    c.stencil_only = state_.stencil_test_enable && state_.mask_rgb == 0xFFFFFFu && state_.mask_alpha == 0 &&
                     !state_.blend_enable && !state_.color_test_enable && !state_.alpha_test_enable &&
                     !state_.clear_mode && !state_.logic_op_enable &&
                     (fb_format_ == PixelFormat::Rgba8888 || fb_format_ == PixelFormat::Rgba5551);
    return c;
}

std::shared_ptr<const detail::SpanState> SoftRaster::make_span(const DrawCtx& c) const {
#if GT_SPAN_AVX2
    static const bool supported = __builtin_cpu_supports("avx2") && [] {
        if (!g_recip_tables.loaded) return false;
        for (int i = 0; i < 128; ++i) {
            detail::Rows::span_recip_b[i] = static_cast<int32_t>(64 * g_recip_tables.recip_b[i] + 63);
            detail::Rows::span_recip_m[i] = static_cast<int32_t>(g_recip_tables.recip_m[i]);
        }
        return true;
    }();
    const GeState& s = c.state;
    if (!supported || c.fb.base == nullptr || c.fb.stride % 8u != 0) return nullptr;
    if (s.depth_test_enable && (c.depth.base == nullptr || c.depth.stride % 8u != 0)) return nullptr;
    auto p = std::make_shared<detail::SpanState>();
    if (c.tex != nullptr) {
        p->texels = c.tex->texels.data();
        for (uint32_t i = 0; i < c.tex->level_count; ++i) {
            const Texture::Level& l = c.tex->levels[i];
            if (!std::has_single_bit(l.width) || !std::has_single_bit(l.height) || l.width > 512 || l.height > 512)
                return nullptr;
            p->levels[i] = {static_cast<int32_t>(l.offset), std::countr_zero(l.width), static_cast<int32_t>(l.width) - 1,
                            static_cast<int32_t>(l.height) - 1, static_cast<float>(l.width * 16u),
                            static_cast<float>(l.height * 16u)};
        }
    }
    p->clamp_u = c.cu;
    p->clamp_v = c.cv;
    p->double_color = s.tex_double_color;
    p->use_alpha = s.tex_use_alpha;
    p->alpha_test = s.alpha_test_enable;
    p->alpha_func = s.alpha_test_func;
    p->alpha_ref = s.alpha_test_ref;
    p->alpha_mask = s.alpha_test_mask;
    p->depth_test = s.depth_test_enable;
    p->depth_write = s.depth_write_enable;
    p->depth_func = s.depth_func;
    p->zmin = static_cast<int32_t>(c.zmin);
    p->zmax = static_cast<int32_t>(c.zmax);
    p->fog = s.fog_enable;
    p->blend = s.blend_enable;
    p->blend_src = s.blend_src;
    p->blend_dst = s.blend_dst;
    p->dither = s.dither_enable;
    p->rgba8888 = fb_format_ == PixelFormat::Rgba8888;
    for (int i = 0; i < 3; ++i) {
        p->fog_color[i] = static_cast<int32_t>(ch(s.fog_color, i));
        p->fix_src[i] = static_cast<int32_t>(ch(s.blend_fix_src, i));
        p->fix_dst[i] = static_cast<int32_t>(ch(s.blend_fix_dst, i));
    }
    std::copy(std::begin(s.dither_matrix), std::end(s.dither_matrix), p->dither_matrix);
    return p;
#else
    (void)c;
    return nullptr;
#endif
}

TextureHandle SoftRaster::upload_texture(const TextureUpload& tex) {
    if (tex.levels == nullptr || tex.level_count == 0) return kNoTexture;
    auto t = std::make_shared<Texture>();
    const uint32_t n = std::min<uint32_t>(tex.level_count, 8u);
    uint32_t valid = 0;
    for (uint32_t i = 0; i < n; ++i) {
        const TextureLevel& l = tex.levels[i];
        if (l.rgba8 == nullptr || l.width == 0 || l.height == 0) break;
        auto& lv = t->levels[i];
        lv.width = l.width;
        lv.height = l.height;
        lv.offset = t->texels.size();
        const size_t count = static_cast<size_t>(l.width) * l.height;
        t->texels.resize(lv.offset + count);
        std::memcpy(t->texels.data() + lv.offset, l.rgba8, count * 4);
        ++valid;
    }
    if (valid == 0) return kNoTexture;
    t->level_count = valid;
    t->width = t->levels[0].width;
    t->height = t->levels[0].height;
    const TextureHandle h = next_handle_++;
    textures_.emplace(h, std::move(t));
    ctx_valid_ = false;
    return h;
}

bool SoftRaster::in_scissor(const GeState& s, int x, int y) const {
    return x >= s.scissor_x0 && x < s.scissor_x1 && y >= s.scissor_y0 && y < s.scissor_y1 &&
           x >= 0 && y >= 0 && static_cast<uint32_t>(x) < fb_stride_;
}

uint32_t SoftRaster::read_pixel(const uint8_t* p) const {
    if (fb_format_ == PixelFormat::Rgba8888) return p[0] | (p[1] << 8) | (p[2] << 16) | (static_cast<uint32_t>(p[3]) << 24);
    const uint32_t v = p[0] | (p[1] << 8);
    auto x5 = [](uint32_t c) { return (c << 3) | (c >> 2); };
    switch (fb_format_) {
    case PixelFormat::Rgb565:
        return x5(v & 31u) | ((((v >> 5) & 63u) << 2 | ((v >> 5) & 63u) >> 4) << 8) | (x5(v >> 11) << 16);
    case PixelFormat::Rgba5551:
        return x5(v & 31u) | (x5((v >> 5) & 31u) << 8) | (x5((v >> 10) & 31u) << 16) | ((v & 0x8000u) ? 0xFF000000u : 0u);
    default: {
        uint32_t o = 0;
        for (int i = 0; i < 4; ++i) o |= (((v >> (4 * i)) & 15u) * 17u) << (8 * i);
        return o;
    }
    }
}

void SoftRaster::write_pixel(uint8_t* p, uint32_t c, uint32_t mask) const {
    const uint32_t r = ch(c, 0), g = ch(c, 1), b = ch(c, 2), a = ch(c, 3);
    if (fb_format_ == PixelFormat::Rgba8888) {
        for (int i = 0; i < 4; ++i)
            if (mask & (1u << i)) p[i] = static_cast<uint8_t>(ch(c, i));
        return;
    }
    uint32_t old = p[0] | (p[1] << 8), nv = 0, keep = 0;
    switch (fb_format_) {
    case PixelFormat::Rgb565:
        nv = (r >> 3) | ((g >> 2) << 5) | ((b >> 3) << 11);
        keep = (mask & 1u ? 0u : 0x001Fu) | (mask & 2u ? 0u : 0x07E0u) | (mask & 4u ? 0u : 0xF800u);
        break;
    case PixelFormat::Rgba5551:
        nv = (r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10) | ((a >> 7) << 15);
        keep = (mask & 1u ? 0u : 0x001Fu) | (mask & 2u ? 0u : 0x03E0u) | (mask & 4u ? 0u : 0x7C00u) | (mask & 8u ? 0u : 0x8000u);
        break;
    default:
        nv = (r >> 4) | ((g >> 4) << 4) | ((b >> 4) << 8) | ((a >> 4) << 12);
        keep = (mask & 1u ? 0u : 0x000Fu) | (mask & 2u ? 0u : 0x00F0u) | (mask & 4u ? 0u : 0x0F00u) | (mask & 8u ? 0u : 0xF000u);
        break;
    }
    const uint32_t v = (old & keep) | (nv & ~keep);
    p[0] = static_cast<uint8_t>(v);
    p[1] = static_cast<uint8_t>(v >> 8);
}

void SoftRaster::write_pixel_protect(uint8_t* p, uint32_t c, uint32_t mask_rgb, uint32_t mask_alpha) const {
    if (fb_format_ == PixelFormat::Rgba8888) {
        for (int i = 0; i < 4; ++i) {
            const uint32_t prot = i < 3 ? ((mask_rgb >> (8 * i)) & 0xFFu) : (mask_alpha & 0xFFu);
            const uint8_t v = static_cast<uint8_t>(ch(c, i));
            p[i] = static_cast<uint8_t>((p[i] & prot) | (v & ~prot));
        }
        return;
    }
    const uint32_t r = ch(c, 0), g = ch(c, 1), b = ch(c, 2), a = ch(c, 3);
    const uint32_t mr = mask_rgb & 0xFFu, mg = (mask_rgb >> 8) & 0xFFu, mb = (mask_rgb >> 16) & 0xFFu;
    const uint32_t ma = mask_alpha & 0xFFu;
    const uint32_t old = p[0] | (p[1] << 8);
    uint32_t nv = 0, keep = 0;
    switch (fb_format_) {
    case PixelFormat::Rgb565:
        nv = (r >> 3) | ((g >> 2) << 5) | ((b >> 3) << 11);
        keep = (mr >> 3) | ((mg >> 2) << 5) | ((mb >> 3) << 11);
        break;
    case PixelFormat::Rgba5551:
        nv = (r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10) | ((a >> 7) << 15);
        keep = (mr >> 3) | ((mg >> 3) << 5) | ((mb >> 3) << 10) | (((ma >> 7) & 1u) << 15);
        break;
    default:
        nv = (r >> 4) | ((g >> 4) << 4) | ((b >> 4) << 8) | ((a >> 4) << 12);
        keep = (mr >> 4) | ((mg >> 4) << 4) | ((mb >> 4) << 8) | ((ma >> 4) << 12);
        break;
    }
    const uint32_t v = (old & keep) | (nv & (~keep & 0xFFFFu));
    p[0] = static_cast<uint8_t>(v);
    p[1] = static_cast<uint8_t>(v >> 8);
}

void SoftRaster::lod_select(const DrawCtx& ctx, const Lod& lod, float auto_grad, float qf, bool& linear,
                            int& level, int& frac) const {
    int detail = lod.bias16;
    if (lod.mode == 0) {
        detail += gelog16(auto_grad) - gelog16(qf);
    } else if (lod.mode == 2) {
        detail += 16 + gelog16(ctx.state.tex_lod_slope) - gelog16(qf);
    }
    linear = detail > 0 ? ctx.min_linear : ctx.mag_linear;
    level = 0;
    frac = 0;
    // Hardware tex_mip: TEXFILTER bit2 gates mips (TEXMODE max level alone does not).
    if (detail > 0 && ctx.max_level > 0) {
        int level8 = std::min(detail, static_cast<int>(ctx.max_level) * 16);
        if (!ctx.mip_linear) level8 += 8;  // nearest level: 0.5 rounds up
        level = level8 >> 4;
        if (level > static_cast<int>(ctx.max_level)) level = static_cast<int>(ctx.max_level);
        frac = ctx.mip_linear ? (level8 & 15) : 0;
    }
}

// GE sampler: coordinates in 1/16 texel (truncated), nearest = >>4, linear =
// (coord - 8) with 4-bit fractions, horizontal lerp then vertical, truncating.
GT_FORCEINLINE uint32_t SoftRaster::sample(const DrawCtx& c, bool linear, int level, int frac,
                            float u, float v) const {
    auto fixed16 = [](float s, uint32_t n) {
        const double d = static_cast<double>(s) * n * 16.0;
        return d >= 2147483647.0 || d <= -2147483648.0 ? INT32_MIN : static_cast<int32_t>(d);
    };
    auto wrap = [&](int32_t i, bool clamp, uint32_t mask, uint32_t max) -> uint32_t {
        if (clamp) return static_cast<uint32_t>(std::clamp(i, 0, static_cast<int>(max)));
        return static_cast<uint32_t>(i) & mask;
    };
    auto at_level = [&](int lv) -> uint32_t {
        const TexSample& L = c.tex_samples[lv];
        const uint32_t w = L.w, h = L.h;
        const int32_t su = fixed16(u, w), sv = fixed16(v, h);
        const uint32_t* tex = L.tex;
        if (!linear)
            return tex[wrap(sv >> 4, c.cv, L.maskv, L.maxv) * w +
                       wrap(su >> 4, c.cu, L.masku, L.maxu)];
        const int32_t bu = su - 8, bv = sv - 8;
        const int fu = bu & 15, fv = bv & 15;
        const uint32_t xa = wrap(bu >> 4, c.cu, L.masku, L.maxu);
        const uint32_t xb = wrap((bu >> 4) + 1, c.cu, L.masku, L.maxu);
        const uint32_t ya = wrap(bv >> 4, c.cv, L.maskv, L.maxv);
        const uint32_t yb = wrap((bv >> 4) + 1, c.cv, L.maskv, L.maxv);
        const uint32_t c00 = tex[ya * w + xa], c10 = tex[ya * w + xb];
        const uint32_t c01 = tex[yb * w + xa], c11 = tex[yb * w + xb];
        return bilinear4(c00, c10, c01, c11, fu, fv);
    };
    const uint32_t c0 = at_level(level);
    if (frac == 0 || !c.mip_linear || c.max_level == 0) return c0;
    const int next = std::min(level + 1, static_cast<int>(c.max_level));
    if (next == level) return c0;
    const uint32_t c1 = at_level(next);
    return lerp4_16(c0, c1, frac);
}

// Dominant exact states (textured modulate+use_alpha, alpha test; optionally the common alpha blend
// pairs). Testing depth before evaluating the fragment is observationally identical because no z-fail
// stencil write exists, and it spares hidden pixels the colour, texture and perspective work.
template <class FragFn>
GT_FORCEINLINE void SoftRaster::shade_fast(const DrawCtx& ctx, int x, int y, uint8_t* px, int z16, FragFn&& frag,
                                           uint64_t& pixels) const {
    const GeState& s = ctx.state;
    uint8_t* zp = s.depth_test_enable ? ctx.depth.at(x, y) : nullptr;
    if (s.depth_test_enable && zp) {
        const int dz = zp[0] | (zp[1] << 8);
        if (!compare(s.depth_func, z16, dz)) return;
    }
    const Frag f = frag();
    int c[4] = {f.c[0], f.c[1], f.c[2], f.c[3]};
    int ma;
    if (ctx.tex) {
        const uint32_t t = sample(ctx, f.linear, f.level, f.frac, f.u, f.v);
        const int tc[4] = {static_cast<int>(ch(t, 0)), static_cast<int>(ch(t, 1)),
                           static_cast<int>(ch(t, 2)), static_cast<int>(ch(t, 3))};
        const int mul = s.tex_double_color ? 2 : 1;
        for (int i = 0; i < 3; ++i)
            c[i] = clamp255((c[i] + 1) * tc[i] * mul / 256);
        ma = s.tex_use_alpha ? (c[3] + 1) * tc[3] / 256 : c[3];
        c[3] = ma;
    } else {
        ma = c[3];
    }
    if (s.alpha_test_enable &&
        !compare(s.alpha_test_func, ma & s.alpha_test_mask, s.alpha_test_ref & s.alpha_test_mask))
        return;
    if (s.fog_enable) {
        const int fg = f.fog;
        for (int i = 0; i < 3; ++i)
            c[i] = (c[i] * fg + static_cast<int>(ch(s.fog_color, i)) * (255 - fg) + 255) / 256;
    }
    if (s.depth_test_enable && s.depth_write_enable && zp) {
        zp[0] = static_cast<uint8_t>(z16);
        zp[1] = static_cast<uint8_t>(z16 >> 8);
    }
    if (s.blend_enable) {
        const uint32_t dst = read_pixel(px);
        const int d[3] = {static_cast<int>(ch(dst, 0)), static_cast<int>(ch(dst, 1)),
                          static_cast<int>(ch(dst, 2))};
        const int sa = c[3];
        for (int i = 0; i < 3; ++i) {
            const int fs = s.blend_src == 6 ? 2 * sa
                           : (s.blend_src == 2 ? sa : static_cast<int>(ch(s.blend_fix_src, i)));
            const int fd = s.blend_dst == 7 ? 255 - 2 * sa
                           : (s.blend_dst == 3 ? 255 - sa : static_cast<int>(ch(s.blend_fix_dst, i)));
            c[i] = blend_term(c[i], fs) + blend_term(d[i], fd);
        }
    }
    const int dither = s.dither_enable ? s.dither_matrix[(y & 3) * 4 + (x & 3)] : 0;
    const int r = clamp255(c[0] + dither), g = clamp255(c[1] + dither), b = clamp255(c[2] + dither);
    if (fb_format_ == PixelFormat::Rgba5551) {
        const uint32_t old = px[0] | (px[1] << 8);
        const uint32_t nv = (static_cast<uint32_t>(r >> 3)) |
                            (static_cast<uint32_t>(g >> 3) << 5) |
                            (static_cast<uint32_t>(b >> 3) << 10) | (old & 0x8000u);
        px[0] = static_cast<uint8_t>(nv);
        px[1] = static_cast<uint8_t>(nv >> 8);
    } else {
        px[0] = static_cast<uint8_t>(r);
        px[1] = static_cast<uint8_t>(g);
        px[2] = static_cast<uint8_t>(b);
    }
    ++pixels;
}

void SoftRaster::stencil_rect(const DrawCtx& ctx, int x0, int x1, int y0, int y1, uint64_t& pixels) const {
    const GeState& s = ctx.state;
    // The new stencil bit for an old bit of 0 and of 1.
    uint16_t after[2];
    for (int bit = 0; bit < 2; ++bit) {
        const int old = bit ? 0xFF : 0;
        const bool pass = compare(s.stencil_func, s.stencil_ref & s.stencil_mask, old & s.stencil_mask);
        int v = old;
        switch (pass ? s.stencil_zpass_op : s.stencil_fail_op) {
        case 1: case 5: v = 0; break;
        case 2: v = s.stencil_ref; break;
        case 3: v = ~old & 0xFF; break;
        case 4: v = 0xFF; break;
        default: break;
        }
        v = (old & ~s.stencil_write_mask) | (v & s.stencil_write_mask);
        after[bit] = (v & 0x80) ? 0x8000u : 0u;
    }
    const uint16_t keep = static_cast<uint16_t>(0x7FFFu | (after[0] ^ after[1])), flip = after[0];
    for (int y = y0; y < y1; ++y) {
        uint8_t* row = ctx.fb.base + (static_cast<size_t>(y) * ctx.fb.stride + static_cast<size_t>(x0)) * 2u;
        for (int x = x0; x < x1; ++x, row += 2) {
            uint16_t v;
            std::memcpy(&v, row, 2);
            v = static_cast<uint16_t>((v & keep) ^ flip);
            std::memcpy(row, &v, 2);
        }
    }
    pixels += static_cast<uint64_t>(x1 - x0) * static_cast<uint64_t>(y1 - y0);
}

void SoftRaster::shade(const DrawCtx& ctx, int x, int y, const Frag& f, uint64_t& pixels) const {
    if (!in_scissor(ctx.state, x, y)) return;
    uint8_t* px = ctx.fb.at(x, y);
    if (px == nullptr) return;
    const GeState& s = ctx.state;

    // Depth range test (MINZ/MAXZ) first; depth is 16-bit on store.
    // Through-mode primitives write raw depth and ignore the range.
    if (!s.clear_mode && !f.through) {
        if (f.z < ctx.zmin || f.z > ctx.zmax) return;
    }
    const int z16 = static_cast<int>(std::clamp<int64_t>(f.z, 0, 65535));
    if (ctx.stencil_only) {
        const bool f8 = fb_format_ == PixelFormat::Rgba8888;
        const int old = f8 ? static_cast<int>(px[3]) : ((px[1] & 0x80u) ? 0xFF : 0);
        auto stencil_val = [&](uint8_t op) -> int {
            switch (op) {
            case 1: return 0;
            case 2: return s.stencil_ref;
            case 3: return ~old & 0xFF;
            case 4: return f8 ? std::min(old + 1, 0xFF) : 0xFF;
            case 5: return f8 ? std::max(old - 1, 0) : 0;
            default: return old;
            }
        };
        auto put_stencil = [&](int v) {
            const int sv = (old & ~s.stencil_write_mask) | (v & s.stencil_write_mask);
            if (f8) px[3] = static_cast<uint8_t>(sv);
            else px[1] = static_cast<uint8_t>((px[1] & 0x7Fu) | (sv & 0x80));
            ++pixels;
        };
        if (!compare(s.stencil_func, s.stencil_ref & s.stencil_mask, old & s.stencil_mask)) {
            put_stencil(stencil_val(s.stencil_fail_op));
            return;
        }
        uint8_t* zp = s.depth_test_enable ? ctx.depth.at(x, y) : nullptr;
        if (s.depth_test_enable && zp) {
            const int dz = zp[0] | (zp[1] << 8);
            if (!compare(s.depth_func, z16, dz)) {
                put_stencil(stencil_val(s.stencil_zfail_op));
                return;
            }
        }
        if (s.depth_test_enable && s.depth_write_enable && zp) {
            zp[0] = static_cast<uint8_t>(z16);
            zp[1] = static_cast<uint8_t>(z16 >> 8);
        }
        put_stencil(stencil_val(s.stencil_zpass_op));
        return;
    }
    if (ctx.fast_tex0) {
        shade_fast(ctx, x, y, px, z16, [&]() -> const Frag& { return f; }, pixels);
        return;
    }
    uint8_t* zp = s.clear_mode ? (s.depth_write_enable ? ctx.depth.at(x, y) : nullptr)
                               : (s.depth_test_enable ? ctx.depth.at(x, y) : nullptr);

    int c[4] = {f.c[0], f.c[1], f.c[2], f.c[3]};
    if (s.clear_mode) {
        write_pixel_protect(px, pack(c[0], c[1], c[2], c[3]), s.mask_rgb, s.mask_alpha);
        if (s.depth_write_enable && zp) {
            zp[0] = static_cast<uint8_t>(z16);
            zp[1] = static_cast<uint8_t>(z16 >> 8);
        }
        ++pixels;
        return;
    }

    if (!s.stencil_test_enable && s.depth_test_enable && zp) {
        const int dz = zp[0] | (zp[1] << 8);
        if (!compare(s.depth_func, z16, dz)) return;
    }

    // Texture function (modulate, the dominant GE function, hoisted out of
    // the generic per-channel switch).
    if (ctx.tex) {
        const uint32_t t = sample(ctx, f.linear, f.level, f.frac, f.u, f.v);
        const int tc[4] = {static_cast<int>(ch(t, 0)), static_cast<int>(ch(t, 1)), static_cast<int>(ch(t, 2)), static_cast<int>(ch(t, 3))};
        const int mul = s.tex_double_color ? 2 : 1;
        const int div = s.tex_double_color ? 128 : 256;
        const bool A = s.tex_use_alpha;
        const int pa = c[3];
        const int ma = A ? (pa + 1) * tc[3] / 256 : pa;
        if (s.tex_func == 0 && !s.tex_double_color) {
            for (int i = 0; i < 3; ++i)
                c[i] = clamp255((c[i] + 1) * tc[i] / 256);
            c[3] = ma;
        } else {
            for (int i = 0; i < 3; ++i) {
                const int p = c[i], tx = tc[i];
                const int env = static_cast<int>(ch(s.tex_env_color, i));
                switch (s.tex_func) {
                case 0: c[i] = (p + 1) * tx * mul / 256; break;
                case 1: c[i] = A ? ((p + 1) * (255 - tc[3]) + (tx + 1) * tc[3]) / div : tx * mul; break;
                case 2: c[i] = ((255 - tx) * p + tx * env + 255) / div; break;
                case 3: c[i] = tx * mul; break;
                default: c[i] = (p + tx) * mul; break;
                }
                c[i] = clamp255(c[i]);
            }
            c[3] = s.tex_func == 1 ? pa : (s.tex_func == 3 ? (A ? tc[3] : pa) : ma);
        }
    }

    if (s.alpha_test_enable) {
        if (!compare(s.alpha_test_func, c[3] & s.alpha_test_mask, s.alpha_test_ref & s.alpha_test_mask)) return;
    }
    if (s.fog_enable) {
        const int fg = f.fog;
        for (int i = 0; i < 3; ++i)
            c[i] = (c[i] * fg + static_cast<int>(ch(s.fog_color, i)) * (255 - fg) + 255) / 256;
    }
    if (s.color_test_enable && s.color_test_func != 1) {
        const uint32_t m = s.color_test_mask & 0xFFFFFFu;
        const uint32_t src = pack(c[0], c[1], c[2], 0) & m, ref = s.color_test_ref & m;
        if (s.color_test_func == 0 || (s.color_test_func == 2 && src != ref) || (s.color_test_func == 3 && src == ref)) return;
    }

    const uint32_t dst = read_pixel(px);
    const int old_stencil = fb_format_ == PixelFormat::Rgb565 ? 0 : static_cast<int>(ch(dst, 3));
    auto stencil_op = [&](uint8_t op) -> int {
        switch (op) {
        case 1: return 0;
        case 2: return s.stencil_ref;  // hardware writes raw ref (masked on store)
        case 3: return ~old_stencil & 0xFF;
        case 4:
            if (fb_format_ == PixelFormat::Rgba5551) return 0xFF;
            return std::min(old_stencil + (fb_format_ == PixelFormat::Rgba4444 ? 0x11 : 1), 0xFF);
        case 5:
            if (fb_format_ == PixelFormat::Rgba5551) return 0;
            return std::max(old_stencil - (fb_format_ == PixelFormat::Rgba4444 ? 0x11 : 1), 0);
        default: return old_stencil;
        }
    };
    auto write_stencil = [&](int value) {
        const int v = (old_stencil & ~s.stencil_write_mask) | (value & s.stencil_write_mask);
        write_pixel_protect(px, (dst & 0x00FFFFFFu) | (static_cast<uint32_t>(v & 0xFF) << 24), 0xFFFFFFu, s.mask_alpha);
    };

    if (s.stencil_test_enable && !compare(s.stencil_func, s.stencil_ref & s.stencil_mask, old_stencil & s.stencil_mask)) {
        write_stencil(stencil_op(s.stencil_fail_op));
        return;
    }
    if (s.depth_test_enable && zp && s.stencil_test_enable) {
        const int dz = zp[0] | (zp[1] << 8);
        if (!compare(s.depth_func, z16, dz)) {
            write_stencil(stencil_op(s.stencil_zfail_op));
            return;
        }
    }
    // Outside clear mode the alpha/stencil byte keeps its old value unless a
    // stencil op changes it; the fragment's alpha is never written.
    int out_alpha = old_stencil;
    if (s.stencil_test_enable) {
        const int v = stencil_op(s.stencil_zpass_op);
        out_alpha = (old_stencil & ~s.stencil_write_mask) | (v & s.stencil_write_mask);
    }
    if (s.depth_test_enable && s.depth_write_enable && zp) {
        zp[0] = static_cast<uint8_t>(z16);
        zp[1] = static_cast<uint8_t>(z16 >> 8);
    }

    int o[3] = {c[0], c[1], c[2]};  // unclamped result (blend may over/underflow)
    if (s.blend_enable && s.blend_equation <= 5) {  // equations 6/7 disable blending
        const int d[3] = {static_cast<int>(ch(dst, 0)), static_cast<int>(ch(dst, 1)), static_cast<int>(ch(dst, 2))};
        const int sa = c[3];
        const int da = fb_format_ == PixelFormat::Rgb565 ? 0 : static_cast<int>(ch(dst, 3));
        auto factor = [&](uint8_t sel, bool is_src, int i) -> int {
            switch (sel) {
            case 0: return is_src ? d[i] : c[i];
            case 1: return 255 - (is_src ? d[i] : c[i]);
            case 2: return sa;
            case 3: return 255 - sa;
            case 4: return da;
            case 5: return 255 - da;
            case 6: return 2 * sa;
            case 7: return 255 - 2 * sa;
            case 8: return 2 * da;
            case 9: return 255 - 2 * da;
            default: return static_cast<int>(ch(is_src ? s.blend_fix_src : s.blend_fix_dst, i));
            }
        };
        for (int i = 0; i < 3; ++i) {
            const int src_term = blend_term(c[i], factor(s.blend_src, true, i));
            const int dst_term = blend_term(d[i], factor(s.blend_dst, false, i));
            switch (s.blend_equation) {
            case 0: o[i] = src_term + dst_term; break;
            case 1: o[i] = src_term - dst_term; break;
            case 2: o[i] = dst_term - src_term; break;
            case 3: o[i] = std::min(c[i], d[i]); break;
            case 4: o[i] = std::max(c[i], d[i]); break;
            default: o[i] = std::abs(c[i] - d[i]); break;
            }
        }
    }
    const int dither = s.dither_enable ? s.dither_matrix[(y & 3) * 4 + (x & 3)] : 0;
    for (int i = 0; i < 3; ++i) c[i] = clamp255(o[i] + dither);
    if (s.logic_op_enable && s.logic_op != 3) {
        for (int i = 0; i < 3; ++i) c[i] = logic(s.logic_op, c[i], static_cast<int>(ch(dst, i))) & 0xFF;
    }
    write_pixel_protect(px, pack(c[0], c[1], c[2], out_alpha), s.mask_rgb, s.mask_alpha);
    ++pixels;
}

SoftRaster::RVert SoftRaster::prepare(const GeVertex& g) const {
    RVert r;
    r.x = g.x16;
    r.y = g.y16;
    r.z = g.z;
    for (int i = 0; i < 4; ++i) r.c[i] = ch(g.rgba, i);
    r.fog = g.fog8;
    r.through = g.through;
    if (g.through) {
        r.q = 1.0;
        r.s = g.s_raw;
        r.t = g.t_raw;
    } else {
        const float q = ge_recip(f24(g.w));
        r.q = q;
        r.s = product_to_f24(static_cast<double>(f24(g.s_raw)) * q);
        r.t = product_to_f24(static_cast<double>(f24(g.t_raw)) * q);
    }
    return r;
}

// Reconstructs GE screen values from a clip-space Vertex (draw() path).
// shortcut: the GE's float24 viewport math is not reproduced here; draw_ge()
// is the exact path (EX-34).
GeVertex SoftRaster::reconstruct(const Vertex& v) const {
    GeVertex g;
    g.rgba = v.rgba;
    const float iw = 1.0f / v.w;
    g.x16 = static_cast<int32_t>(std::floor((v.x * iw + 1.0f) * (kLogicalW * 0.5f) * 16.0f + 0.5f));
    g.y16 = static_cast<int32_t>(std::floor((v.y * iw + 1.0f) * (kLogicalH * 0.5f) * 16.0f + 0.5f));
    g.z = static_cast<int32_t>(std::lround(v.z * iw * 65535.0f));
    g.w = v.w;
    g.s_raw = v.u;
    g.t_raw = v.v;
    g.fog8 = fog_factor8(v.fog);
    g.through = false;
    return g;
}

bool SoftRaster::culled(const DrawCtx& ctx, const RVert* p, size_t m) const {
    const GeState& s = ctx.state;
    if (!s.cull_enable || s.clear_mode) return false;
    int64_t area = 0;
    for (size_t i = 0; i < m; ++i) {
        const RVert& a = p[i];
        const RVert& b = p[(i + 1) % m];
        area += static_cast<int64_t>(a.x) * b.y - static_cast<int64_t>(b.x) * a.y;
    }
    // y points down on screen: negative shoelace area = counter-clockwise as seen.
    const bool ccw = area < 0;
    const bool front = ccw == s.cull_front_ccw;
    return front == s.cull_front_face;
}

// Depth at vertices: clamp to 16 bits with depth clamp, else a vertex outside
// 0..65535 drops the primitive. Through mode uses z as given.
bool SoftRaster::depth_ok(const DrawCtx& ctx, RVert* p, size_t n, bool through) const {
    const GeState& s = ctx.state;
    if (through || s.clear_mode) return true;
    for (size_t i = 0; i < n; ++i) {
        if (p[i].z >= 0 && p[i].z <= 65535) continue;
        if (!s.depth_clamp_enable) return false;
        p[i].z = std::clamp<int64_t>(p[i].z, 0, 65535);
    }
    return true;
}

bool SoftRaster::build_tri_task(const DrawCtx& ctx, const RVert& a, const RVert& b, const RVert& c2,
                                TriTask& t) const {
    // Integer 12.4 edge functions sampled at pixel centres (16k+8); left/top
    // edges inclusive, right/flat-bottom edges exclusive (bias -1).
    const int64_t area = static_cast<int64_t>(b.x - a.x) * (c2.y - a.y) - static_cast<int64_t>(c2.x - a.x) * (b.y - a.y);
    if (area == 0) return false;
    const GeState& s = ctx.state;
    const int64_t sign = area > 0 ? 1 : -1;
    t.ctx = &ctx;
    t.lod = lod_of(ctx.state);
    // Pixels whose centre (16k + 8) lies within the triangle's extent.
    t.x0 = std::max({0, s.scissor_x0, (std::min({a.x, b.x, c2.x}) + 7) >> 4});
    t.x1 = std::min({static_cast<int>(fb_stride_), s.scissor_x1, ((std::max({a.x, b.x, c2.x}) - 8) >> 4) + 1});
    t.y0 = std::max({0, s.scissor_y0, (std::min({a.y, b.y, c2.y}) + 7) >> 4});
    t.y1 = std::min(s.scissor_y1, ((std::max({a.y, b.y, c2.y}) - 8) >> 4) + 1);
    if (t.x0 >= t.x1 || t.y0 >= t.y1) return false;
    auto make = [&](const RVert& p, const RVert& q) {
        Edge e{sign * (q.x - p.x), sign * (q.y - p.y), p.x, p.y, 0};
        e.bias = (e.dy < 0 || (e.dy == 0 && e.dx > 0)) ? 0 : -1;
        return e;
    };
    t.e0 = make(b, c2);
    t.e1 = make(c2, a);
    t.e2 = make(a, b);

    const int32_t X[3] = {a.x, b.x, c2.x}, Y[3] = {a.y, b.y, c2.y};
    int idx[3] = {0, 1, 2};
    std::sort(idx, idx + 3, [&](int i, int j) { return Y[i] < Y[j] || (Y[i] == Y[j] && X[i] < X[j]); });
    const int64_t cross = static_cast<int64_t>(X[idx[2]] - X[idx[0]]) * (Y[idx[1]] - Y[idx[0]]) -
                          static_cast<int64_t>(Y[idx[2]] - Y[idx[0]]) * (X[idx[1]] - X[idx[0]]);
    const bool flat_tri = Y[idx[0]] == Y[idx[1]] || Y[idx[1]] == Y[idx[2]];
    t.right_anchored = cross > 0 && !flat_tri;
    int anchor = 0;
    for (int k = 1; k < 3; ++k) {
        const bool better = t.right_anchored
                                ? (X[k] > X[anchor] || (X[k] == X[anchor] && Y[k] < Y[anchor]))
                                : (X[k] < X[anchor] || (X[k] == X[anchor] && Y[k] < Y[anchor]));
        if (better) anchor = k;
    }
    const PlaneBasis basis = plane_basis(X, Y);
    auto plane = [&](int64_t va, int64_t vb, int64_t vc) {
        const int64_t V[3] = {va, vb, vc};
        return compute_plane(X, Y, V, anchor, basis);
    };
    const bool flat = s.flat_shading;
    for (int i = 0; i < 4; ++i)
        t.col[i] = flat ? Plane{0, 0, c2.c[i] * 16384} : plane(a.c[i], b.c[i], c2.c[i]);
    const bool flat_z = a.z == b.z && b.z == c2.z;
    t.zp = flat_z ? Plane{0, 0, a.z * 16384} : plane(a.z, b.z, c2.z);
    t.fp = plane(a.fog, b.fog, c2.fog);
    t.textured = ctx.tex != nullptr && !s.clear_mode;
    t.through = a.through;
    t.q_const = false;
    t.q_pos = true;
    t.r_const = 0.0;
    if (t.textured) {
        const double S[3] = {a.s, b.s, c2.s}, T[3] = {a.t, b.t, c2.t}, Q[3] = {a.q, b.q, c2.q};
        t.sp = uv_plane(X, Y, S, anchor, basis);
        t.tp = uv_plane(X, Y, T, anchor, basis);
        t.qp = uv_plane(X, Y, Q, anchor, basis);
        t.auto_grad = static_cast<float>(std::max(uv_plane_grad(t.sp, ctx.tex_w),
                                                  uv_plane_grad(t.tp, ctx.tex_h)));
        if (t.qp.plane.kx == 0 && t.qp.plane.ky == 0) {
            t.q_const = true;
            const float qf = f24(static_cast<float>(plane_shifted(t.qp, t.qp.plane.base)));
            if (!(qf > 0.0f)) t.q_pos = false;
            else t.r_const = ge_recip(qf);
        }
    }
    return true;
}

#if GT_SPAN_AVX2
struct SoftRaster::RowPainter {
    using Rows = detail::Rows;
    const DrawCtx& ctx;
    const detail::SpanState& state;
    int planes;
    int64_t step[Rows::kPlanes], step_y[Rows::kPlanes], at[Rows::kPlanes];  // at: pixel x0 of the current row
    int x0;
    bool all_fit = true;
    std::optional<Rows> rows;

    // The planes at (x0, y0); the primitive covers at most w x h pixels from there.
    RowPainter(const DrawCtx& c, const Plane* col, const Plane& z, const Plane& fog, const UvPlane* stq,
               bool textured, bool through, bool q_const, bool q_pos, double r_const, int x, int y, int w, int h)
        : ctx(c), state(*c.span), planes(textured ? Rows::kPlanes : Rows::S), x0(x) {
        const Plane* p[Rows::kPlanes] = {&col[0], &col[1], &col[2], &col[3], &z, &fog,
                                         &stq[0].plane, &stq[1].plane, &stq[2].plane};
        float scale[3] = {};
        if (textured) {
            for (int i = 0; i < 3; ++i) {
                if (std::abs(stq[i].shift) > 90) return;  // keeps the products and reciprocals normal floats
                scale[i] = static_cast<float>(stq[i].mult);
            }
        }
        const int64_t px = 16 * static_cast<int64_t>(x) + 8, py = 16 * static_cast<int64_t>(y) + 8;
        for (int i = 0; i < planes; ++i) {
            at[i] = p[i]->base + p[i]->kx * px + p[i]->ky * py;
            step[i] = p[i]->kx * 16;
            step_y[i] = p[i]->ky * 16;
            const int64_t dx = step[i] * (w - 1), dy = step_y[i] * (h - 1);
            all_fit &= fits(at[i] + std::min<int64_t>(dx, 0) + std::min<int64_t>(dy, 0)) &&
                       fits(at[i] + std::max<int64_t>(dx, 0) + std::max<int64_t>(dy, 0));
        }
        rows.emplace(state, scale, step, !through, q_const, q_pos, static_cast<float>(r_const));
    }

    static bool fits(int64_t v) { return v == static_cast<int32_t>(v); }

    // Pixels x0 + first .. x0 + last of row y; false when they need the scalar path.
    bool draw(int y, int64_t first, int64_t last, const detail::SpanLod* lods, uint64_t& pixels) {
        if (!rows) return false;
        const Surface &fb = ctx.fb, &depth = ctx.depth;
        const uint32_t dy = depth.swizzled ? detail::swizzle_depth_y(static_cast<uint32_t>(y)) : static_cast<uint32_t>(y);
        if ((static_cast<uint32_t>(y) + 1u) * fb.stride * fb.bytes > fb.avail) return false;
        if (state.depth_test && (dy + 1u) * depth.stride * 2u > depth.avail) return false;
        const int64_t block = ((x0 + first) & ~int64_t{7}) - x0;
        int32_t start[Rows::kPlanes];
        for (int i = 0; i < planes; ++i) {
            if (!all_fit && !(fits(at[i] + step[i] * first) && fits(at[i] + step[i] * last))) return false;
            start[i] = static_cast<int32_t>(at[i] + step[i] * block);
        }
        uint8_t* depth_row = state.depth_test ? depth.base + static_cast<size_t>(dy) * depth.stride * 2u : nullptr;
        const auto depth_at = [&](int x) {
            const uint32_t ux = static_cast<uint32_t>(x);
            return depth_row + (depth.swizzled ? detail::swizzle_depth_x(ux) : ux) * 2u;
        };
        pixels += rows->draw(y, x0 + static_cast<int>(first), x0 + static_cast<int>(last), start,
                             fb.base + static_cast<size_t>(y) * fb.stride * fb.bytes, depth_at, lods);
        return true;
    }
    void next_row() {
        for (int i = 0; i < planes; ++i) at[i] += step_y[i];
    }
};
#endif

void SoftRaster::render_tri_task(const TriTask& t, int tx0, int tx1, int ty0, int ty1,
                                 uint64_t& pixels) const {
    const int x0 = std::max(t.x0, tx0), x1 = std::min(t.x1, tx1);
    const int y0 = std::max(t.y0, ty0), y1 = std::min(t.y1, ty1);
    if (x0 >= x1 || y0 >= y1) return;
    const DrawCtx& ctx = *t.ctx;
    const int64_t px0 = 16 * static_cast<int64_t>(x0) + 8;
    const int64_t py0 = 16 * static_cast<int64_t>(y0) + 8;
    int64_t e0v = t.e0.at(px0, py0), e1v = t.e1.at(px0, py0), e2v = t.e2.at(px0, py0);
    int64_t colv[4], ckx[4], cky[4];
    for (int i = 0; i < 4; ++i) {
        colv[i] = t.col[i].base + t.col[i].kx * px0 + t.col[i].ky * py0;
        ckx[i] = t.col[i].kx * 16;
        cky[i] = t.col[i].ky * 16;
    }
    int64_t zv = t.zp.base + t.zp.kx * px0 + t.zp.ky * py0;
    int64_t fv = t.fp.base + t.fp.kx * px0 + t.fp.ky * py0;
    const int64_t zkx = t.zp.kx * 16, zky = t.zp.ky * 16;
    const int64_t fkx = t.fp.kx * 16, fky = t.fp.ky * 16;
    int64_t sv = 0, tv = 0, qv = 0, skx = 0, sky = 0, tkx = 0, tky = 0, qkx = 0, qky = 0;
    if (t.textured) {
        sv = t.sp.plane.base + t.sp.plane.kx * px0 + t.sp.plane.ky * py0;
        tv = t.tp.plane.base + t.tp.plane.kx * px0 + t.tp.plane.ky * py0;
        qv = t.qp.plane.base + t.qp.plane.kx * px0 + t.qp.plane.ky * py0;
        skx = t.sp.plane.kx * 16; sky = t.sp.plane.ky * 16;
        tkx = t.tp.plane.kx * 16; tky = t.tp.plane.ky * 16;
        qkx = t.qp.plane.kx * 16; qky = t.qp.plane.ky * 16;
    }
    const int64_t se0x = -t.e0.dy * 16, se1x = -t.e1.dy * 16, se2x = -t.e2.dy * 16;
    const int64_t se0y = t.e0.dx * 16, se1y = t.e1.dx * 16, se2y = t.e2.dx * 16;
    // Edge functions are linear, so their maximum over the tile is at a corner: skip a tile no pixel of
    // which can be inside.
    const auto outside = [&](int64_t v, int64_t sx, int64_t sy) {
        return v + std::max<int64_t>(0, sx * (x1 - 1 - x0)) + std::max<int64_t>(0, sy * (y1 - 1 - y0)) < 0;
    };
    if (outside(e0v, se0x, se0y) || outside(e1v, se1x, se1y) || outside(e2v, se2x, se2y)) return;
    // The sampler and mip level depend on the pixel only when the LOD can select between them.
    const bool lod_varies = t.textured && (ctx.max_level > 0 || ctx.min_linear != ctx.mag_linear);
#if GT_SPAN_AVX2
    std::optional<RowPainter> painter;
    if (ctx.span) {
        const UvPlane stq[3] = {t.sp, t.tp, t.qp};
        painter.emplace(ctx, t.col, t.zp, t.fp, stq, t.textured, t.through, t.q_const, t.q_pos, t.r_const, x0, y0,
                        x1 - x0, y1 - y0);
    }
#endif
    for (int y = y0; y < y1; ++y) {
        // Covered columns of the row relative to x0, not limited to the tile (the LOD pixel may lie outside).
        int64_t lo = -static_cast<int64_t>(x0), hi = static_cast<int64_t>(fb_stride_) - 1 - x0;
        const auto narrow = [&](int64_t v, int64_t step) {  // v + step * d >= 0
            if (step > 0) lo = std::max(lo, -floor_div(v, step));
            else if (step < 0) hi = std::min(hi, floor_div(v, -step));
            else if (v < 0) hi = INT32_MIN;
        };
        narrow(e0v, se0x);
        narrow(e1v, se1x);
        narrow(e2v, se2x);
        const int64_t first = std::max<int64_t>(lo, 0), last = std::min<int64_t>(hi, x1 - 1 - x0);
        struct Sampler {
            bool linear;
            int level = 0, frac = 0;
        };
        // One LOD per 4-pixel span, taken at its second (third for right-anchored triangles) pixel, else at
        // the outermost covered one.
        const auto span_lod = [&](int64_t span) {
            Sampler l{ctx.mag_linear};
            if (!lod_varies) return l;
            const int64_t from = std::max(span, lo), to = std::min(span + 3, hi);
            int64_t pick = span + (t.right_anchored ? 2 : 1);
            if (pick < from || pick > to) pick = t.right_anchored ? to : from;
            const float qf = f24(static_cast<float>(plane_shifted(t.qp, qv + qkx * pick)));
            lod_select(ctx, t.lod, t.auto_grad, qf, l.linear, l.level, l.frac);
            return l;
        };
        bool drawn = false;
#if GT_SPAN_AVX2
        if (painter && first <= last) {
            detail::SpanLod lods[kTileW / 4];
            if (t.textured) {
                const int64_t block = ((x0 + first) & ~int64_t{7}) - x0;
                for (int64_t span = ((x0 + first) & ~int64_t{3}) - x0; span <= last; span += 4) {
                    const Sampler l = span_lod(span);
                    const bool blend = l.frac != 0 && ctx.mip_linear;
                    lods[(span - block) / 4] = {l.level, blend ? std::min(l.level + 1, static_cast<int>(ctx.max_level)) : l.level,
                                                blend ? l.frac : 0, l.linear};
                }
            }
            drawn = painter->draw(y, first, last, lods, pixels);
        }
        if (painter) painter->next_row();
#endif
        int span_key = INT32_MIN;
        Sampler lod{ctx.mag_linear};
        for (int64_t d = first; d <= last && !drawn; ++d) {
            const int x = x0 + static_cast<int>(d);
            if (lod_varies && (x >> 2) != span_key) {
                span_key = x >> 2;
                lod = span_lod((x & ~3) - x0);
            }
            const int64_t z = std::max<int64_t>((zv + zkx * d) >> 14, 0);
            const auto frag = [&] {
                Frag f;
                for (int i = 0; i < 4; ++i)
                    f.c[i] = static_cast<int>(std::clamp<int64_t>((colv[i] + ckx[i] * d) >> 14, 0, 255));
                f.z = z;
                f.fog = static_cast<int>(std::clamp<int64_t>((fv + fkx * d) >> 14, 0, 255));
                f.through = t.through;
                f.linear = lod.linear;
                f.level = lod.level;
                f.frac = lod.frac;
                f.u = f.v = 0.0f;
                if (t.textured)
                    plane_uv_raw(t.sp, t.tp, t.qp, sv + skx * d, tv + tkx * d, qv + qkx * d,
                                 t.q_const, t.q_pos, t.r_const, f.u, f.v);
                return f;
            };
            if (ctx.fast_tex0) {
                if (!t.through && (z < ctx.zmin || z > ctx.zmax)) continue;
                if (uint8_t* px = ctx.fb.at(x, y))
                    shade_fast(ctx, x, y, px, static_cast<int>(std::min<int64_t>(z, 65535)), frag, pixels);
            } else {
                shade(ctx, x, y, frag(), pixels);
            }
        }
        e0v += se0y; e1v += se1y; e2v += se2y;
        for (int i = 0; i < 4; ++i) colv[i] += cky[i];
        zv += zky; fv += fky; sv += sky; tv += tky; qv += qky;
    }
}

// GE sprite: colour/depth/fog from the second vertex; s/t/q planes through
// three corners (Library 20261216T163000Z section 7); coverage ends (x2+7)>>4
// exclusive. shortcut: the Library reading (centres 16k+7, first column
// (x1+6)>>4) renders GT's menu text worse than PPSSPP's actual output, which
// matches centres at 16k+8 / first column (x1+7)>>4; using the latter until
// hardware cases decide (EX-31).
bool SoftRaster::build_sprite_task(const DrawCtx& ctx, const GeVertex& g0, const GeVertex& g1,
                                   SpriteTask& t) const {
    RVert v[2] = {prepare(g0), prepare(g1)};
    if (!depth_ok(ctx, v, 2, g0.through)) return false;
    const GeState& s = ctx.state;
    const int32_t left = std::min(v[0].x, v[1].x), rightx = std::max(v[0].x, v[1].x);
    const int32_t top = std::min(v[0].y, v[1].y), bottom = std::max(v[0].y, v[1].y);
    const bool right = v[0].x < v[1].x, down = v[0].y < v[1].y;
    const bool swap_st = right != down, blf = right && !down;
    t.ctx = &ctx;
    t.lod = lod_of(ctx.state);
    t.x0 = std::max<int>(0, std::max((left + 6) >> 4, s.scissor_x0));
    t.x1 = std::min<int>(static_cast<int>(fb_stride_), std::min((rightx + 7) >> 4, s.scissor_x1));
    t.y0 = std::max<int>(0, std::max((top + 7) >> 4, s.scissor_y0));
    t.y1 = std::min<int>(s.scissor_y1, (bottom + 7) >> 4);

    for (int i = 0; i < 4; ++i) t.f.c[i] = static_cast<int>(v[1].c[i]);
    t.f.z = v[1].z;
    t.f.fog = static_cast<int>(v[1].fog);
    t.f.u = t.f.v = 0.0f;
    t.f.level = 0;
    t.f.frac = 0;
    t.f.through = g0.through;
    t.textured = ctx.tex != nullptr && !s.clear_mode;
    t.q_const = false;
    t.q_pos = true;
    t.r_const = 0.0;
    if (t.textured) {
        const int32_t CX[3] = {left, rightx, blf ? rightx : left};
        const int32_t CY[3] = {blf ? bottom : top, top, bottom};
        double S[3], T[3], Q[3];
        for (int k = 0; k < 3; ++k) {
            const int xs = CX[k] == v[0].x ? 0 : 1, ys = CY[k] == v[0].y ? 0 : 1;
            S[k] = v[swap_st ? ys : xs].s;
            T[k] = v[swap_st ? xs : ys].t;
            Q[k] = v[xs].q;
        }
        const int anchor = plane_anchor(CX, CY);
        const PlaneBasis basis = plane_basis(CX, CY);
        t.sp = uv_plane(CX, CY, S, anchor, basis);
        t.tp = uv_plane(CX, CY, T, anchor, basis);
        t.qp = uv_plane(CX, CY, Q, anchor, basis);
        t.auto_grad = static_cast<float>(std::max(uv_plane_grad(t.sp, ctx.tex_w),
                                                  uv_plane_grad(t.tp, ctx.tex_h)));
        if (t.qp.plane.kx == 0 && t.qp.plane.ky == 0) {
            t.q_const = true;
            const float qf = f24(static_cast<float>(plane_shifted(t.qp, t.qp.plane.base)));
            if (!(qf > 0.0f)) t.q_pos = false;
            else t.r_const = ge_recip(qf);
        }
    }
    return true;
}

void SoftRaster::render_sprite_task(const SpriteTask& t, int tx0, int tx1, int ty0, int ty1,
                                    uint64_t& pixels) const {
    const int x0 = std::max(t.x0, tx0), x1 = std::min(t.x1, tx1);
    int y0 = std::max(t.y0, ty0);
    const int y1 = std::min(t.y1, ty1);
    if (x0 >= x1 || y0 >= y1) return;
    const DrawCtx& ctx = *t.ctx;
    if (ctx.stencil_only && !ctx.state.depth_test_enable && fb_format_ == PixelFormat::Rgba5551 &&
        ctx.fb.base != nullptr && static_cast<uint64_t>(y1) * ctx.fb.stride * 2u <= ctx.fb.avail) {
        if (t.f.through || (t.f.z >= ctx.zmin && t.f.z <= ctx.zmax)) stencil_rect(ctx, x0, x1, y0, y1, pixels);
        return;
    }
    Frag f = t.f;
    const int64_t px0 = 16 * static_cast<int64_t>(x0) + 8;
    const int64_t py0 = 16 * static_cast<int64_t>(y0) + 8;
    int64_t sv = 0, tv = 0, qv = 0, skx = 0, sky = 0, tkx = 0, tky = 0, qkx = 0, qky = 0;
    if (t.textured) {
        sv = t.sp.plane.base + t.sp.plane.kx * px0 + t.sp.plane.ky * py0;
        tv = t.tp.plane.base + t.tp.plane.kx * px0 + t.tp.plane.ky * py0;
        qv = t.qp.plane.base + t.qp.plane.kx * px0 + t.qp.plane.ky * py0;
        skx = t.sp.plane.kx * 16; sky = t.sp.plane.ky * 16;
        tkx = t.tp.plane.kx * 16; tky = t.tp.plane.ky * 16;
        qkx = t.qp.plane.kx * 16; qky = t.qp.plane.ky * 16;
    }
#if GT_SPAN_AVX2
    const bool in_range = f.through || (f.z >= ctx.zmin && f.z <= ctx.zmax);
    if (ctx.span && (!t.textured || t.q_const)) {
        if (!in_range) return;
        Plane col[4], z, fog;
        for (int i = 0; i < 4; ++i) col[i].base = static_cast<int64_t>(f.c[i]) << 14;
        z.base = std::clamp<int64_t>(f.z, 0, 65535) << 14;
        fog.base = static_cast<int64_t>(f.fog) << 14;
        const UvPlane stq[3] = {t.sp, t.tp, t.qp};
        detail::SpanLod lods[kTileW / 4];
        if (t.textured) {
            lod_select(ctx, t.lod, t.auto_grad, f24(static_cast<float>(plane_shifted(t.qp, qv))), f.linear, f.level, f.frac);
            const bool blend = f.frac != 0 && ctx.mip_linear;
            std::fill(std::begin(lods), std::end(lods),
                      detail::SpanLod{f.level, blend ? std::min(f.level + 1, static_cast<int>(ctx.max_level)) : f.level,
                                      blend ? f.frac : 0, f.linear});
        }
        RowPainter painter(ctx, col, z, fog, stq, t.textured, f.through, t.q_const, t.q_pos, t.r_const, x0, y0,
                           x1 - x0, y1 - y0);
        int y = y0;
        for (; y < y1 && painter.draw(y, 0, x1 - 1 - x0, lods, pixels); ++y) painter.next_row();
        if (y == y1) return;
        sv += sky * (y - y0); tv += tky * (y - y0); qv += qky * (y - y0);
        y0 = y;
    }
#endif
    for (int y = y0; y < y1; ++y) {
        int64_t sr = sv, tr = tv, qr = qv;
        for (int x = x0; x < x1; ++x) {
            if (t.textured) {
                plane_uv_raw(t.sp, t.tp, t.qp, sr, tr, qr, t.q_const, t.q_pos, t.r_const, f.u, f.v);
                const float qf = f24(static_cast<float>(plane_shifted(t.qp, qr)));
                lod_select(ctx, t.lod, t.auto_grad, qf, f.linear, f.level, f.frac);
            }
            shade(ctx, x, y, f, pixels);
            sr += skx; tr += tkx; qr += qkx;
        }
        sv += sky; tv += tky; qv += qky;
    }
}

bool SoftRaster::clip_poly(const DrawCtx& ctx, const Vertex& a, const Vertex& b, const Vertex& c,
                           std::array<RVert, 8>& rv, size_t& m) const {
    // Clip against w >= kMinW in clip space, then reconstruct GE screen values.
    std::array<Vertex, 8> in{a, b, c}, out{};
    size_t n = 3, k = 0;
    for (size_t i = 0; i < n; ++i) {
        const Vertex& p = in[i];
        const Vertex& q = in[(i + 1) % n];
        const bool pin = p.w >= kMinW, qin = q.w >= kMinW;
        if (pin) out[k++] = p;
        if (pin != qin) out[k++] = lerp(p, q, (kMinW - p.w) / (q.w - p.w));
    }
    if (k < 3) return false;
    for (size_t i = 0; i < k; ++i) rv[i] = prepare(reconstruct(out[i]));
    m = k;
    if (culled(ctx, rv.data(), m) || !depth_ok(ctx, rv.data(), m, false)) return false;
    return true;
}

void SoftRaster::emit_rvert_triangle(const DrawCtx& ctx, const RVert& a, const RVert& b, const RVert& c,
                                     std::vector<TriTask>& out, uint64_t& tri_count) const {
    TriTask t;
    if (!build_tri_task(ctx, a, b, c, t)) return;
    ++tri_count;
    out.push_back(t);
}

void SoftRaster::emit_clip_triangle(const DrawCtx& ctx, const Vertex& a, const Vertex& b, const Vertex& c,
                                    std::vector<TriTask>& out, uint64_t& tri_count) const {
    std::array<RVert, 8> rv{};
    size_t m = 0;
    if (!clip_poly(ctx, a, b, c, rv, m)) return;
    for (size_t i = 1; i + 1 < m; ++i) emit_rvert_triangle(ctx, rv[0], rv[i], rv[i + 1], out, tri_count);
}

// Guard band: screen XY (12.4 before OFFSET) must lie in 0..4095.9375.
bool SoftRaster::in_guard_band(const GeState& s, const GeVertex& g) {
    const int64_t px = static_cast<int64_t>(g.x16) + s.vp_xoffset;
    const int64_t py = static_cast<int64_t>(g.y16) + s.vp_yoffset;
    return px >= 0 && px <= 65535 && py >= 0 && py <= 65535;
}

SoftRaster::TriVertex SoftRaster::tri_vertex(const DrawCtx& ctx, const GeVertex& g) const {
    TriVertex v{prepare(g), &g, true, false};
    if (g.through) return v;
    const GeState& s = ctx.state;
    v.usable = in_guard_band(s, g);
    if (s.depth_clamp_enable) {
        v.behind = ge_add(f24(g.clip_z), f24(g.w)) < 0.0f;
    } else {
        // Z clip disabled: no near clip; any vertex behind camera (w <= 0)
        // or with screen Z outside 0..65536 drops the triangle.
        v.usable = v.usable && g.w > 0.0f && g.z >= 0 && g.z <= 65535;
    }
    return v;
}

void SoftRaster::emit_ge_triangle(const DrawCtx& ctx, const TriVertex& a, const TriVertex& b, const TriVertex& c,
                                  std::vector<TriTask>& out, uint64_t& tri_count) const {
    const GeState& s = ctx.state;
    if (!(a.behind || b.behind || c.behind)) {
        if (!a.usable || !b.usable || !c.usable) return;
        RVert rv[3] = {a.r, b.r, c.r};
        if (culled(ctx, rv, 3) || !depth_ok(ctx, rv, 3, a.r.through)) return;
        emit_rvert_triangle(ctx, rv[0], rv[1], rv[2], out, tri_count);
        return;
    }
    const GeVertex* g[3] = {a.g, b.g, c.g};
    ClipV cv[3];
    float d[3];
    for (int i = 0; i < 3; ++i) {
        cv[i].x = g[i]->clip_x;
        cv[i].y = g[i]->clip_y;
        cv[i].z = g[i]->clip_z;
        cv[i].w = g[i]->w;
        cv[i].u = g[i]->s_raw;
        cv[i].v = g[i]->t_raw;
        cv[i].rgba = g[i]->rgba;
        cv[i].fog8 = g[i]->fog8;
        d[i] = clip_plane_d(cv[i]);
    }
    // Sutherland-Hodgman against z + w >= 0, preserving vertex order/winding.
    struct OutV { ClipV v; int orig; };
    OutV poly[5];
    int n = 0;
    for (int i = 0; i < 3; ++i) {
        const int k = i;
        const int j = (i + 1) % 3;
        const bool jin = d[j] >= 0.0f, kin = d[k] >= 0.0f;
        if (jin) {
            if (!kin) poly[n++] = {clip_lerp(cv[j], cv[k], d[j], d[k]), -1};
            poly[n++] = {cv[j], j};
        } else if (kin) {
            poly[n++] = {clip_lerp(cv[k], cv[j], d[k], d[j]), -1};
        }
    }
    if (n < 3) return;
    GeVertex og[5];
    RVert rv[5];
    for (int i = 0; i < n; ++i) {
        if (poly[i].orig >= 0) {
            const GeVertex& src = *g[poly[i].orig];
            if (!in_guard_band(s, src)) return;
            og[i] = src;
            rv[i] = prepare(og[i]);
        } else {
            const ClipV& v = poly[i].v;
            GeVertex& o = og[i];
            o = GeVertex{};
            o.clip_x = v.x; o.clip_y = v.y; o.clip_z = v.z;
            o.w = v.w;
            o.rgba = v.rgba;
            o.s_raw = v.u; o.t_raw = v.v;
            o.fog8 = v.fog8;
            const float px_f = ge_viewport_scaled(v.x, v.w, s.vp_xscale, s.vp_xcenter);
            const float py_f = ge_viewport_scaled(v.y, v.w, s.vp_yscale, s.vp_ycenter);
            const float pz_f = ge_viewport_scaled(v.z, v.w, s.vp_zscale, s.vp_zcenter);
            const int64_t px16 = sat_i64(std::floor(px_f * 16.0f));
            const int64_t py16 = sat_i64(std::floor(py_f * 16.0f));
            if (px16 < 0 || px16 > 65535 || py16 < 0 || py16 > 65535) return;
            const int64_t dx = px16 - s.vp_xoffset, dy = py16 - s.vp_yoffset;
            o.x16 = static_cast<int32_t>(std::clamp<int64_t>(dx, INT32_MIN, INT32_MAX));
            o.y16 = static_cast<int32_t>(std::clamp<int64_t>(dy, INT32_MIN, INT32_MAX));
            const int64_t zf = sat_i64(std::floor(pz_f));
            o.z = static_cast<int32_t>(std::clamp<int64_t>(zf, INT32_MIN, INT32_MAX));
            rv[i] = prepare(o);
        }
    }
    if (culled(ctx, rv, n) || !depth_ok(ctx, rv, n, false)) return;
    for (int i = 1; i + 1 < n; ++i)
        emit_rvert_triangle(ctx, rv[0], rv[i], rv[i + 1], out, tri_count);
}

// PSP GE line rasterization: diamond-exit rule (measured on a PSP). Endpoints are 12.4 GE screen coords; a pixel is lit
// when the segment passes its diamond (|dx|+|dy| < 8 twips about the 16k+8
// centre), except a diamond containing the end point (endpoint on the allowed
// half-boundary counts inside). Boundary touches count only on the upper half
// for x-major lines and the left half for y-major lines, never major corners.
// Colour/depth/fog use a 14-fraction-bit gradient along the major axis.
SoftRaster::LineTask SoftRaster::build_line_task(const DrawCtx& ctx, const GeVertex& ga, const GeVertex& gb) const {
    LineTask t;
    t.ctx = &ctx;
    t.lod = lod_of(ctx.state);
    t.a = ga;
    t.b = gb;
    if (!ga.through && !(ga.w > 0.0f)) return t;
    if (!gb.through && !(gb.w > 0.0f)) return t;
    if (ga.x16 == gb.x16 && ga.y16 == gb.y16) return t;
    const GeState& s = ctx.state;
    const auto [left, right] = std::minmax(ga.x16, gb.x16);
    const auto [top, bottom] = std::minmax(ga.y16, gb.y16);
    t.x0 = std::max({0, s.scissor_x0, (left >> 4) - 1});
    t.x1 = std::min({static_cast<int>(fb_stride_), s.scissor_x1, (right >> 4) + 2});
    t.y0 = std::max({0, s.scissor_y0, (top >> 4) - 1});
    t.y1 = std::min(s.scissor_y1, (bottom >> 4) + 2);
    return t;
}

void SoftRaster::render_line_task(const LineTask& task, int tx0, int tx1, int ty0, int ty1, uint64_t& pixels) const {
    const int lo_x = std::max(task.x0, tx0), hi_x = std::min(task.x1, tx1);
    const int lo_y = std::max(task.y0, ty0), hi_y = std::min(task.y1, ty1);
    if (lo_x >= hi_x || lo_y >= hi_y) return;
    const DrawCtx& ctx = *task.ctx;
    // Lines and points have no gradient: only a constant level selects the sampler.
    const bool constant = (task.lod.mode & 1u) != 0;
    const bool linear = constant && task.lod.bias16 > 0 ? ctx.min_linear : ctx.mag_linear;
    const GeVertex& ga = task.a;
    const GeVertex& gb = task.b;
    if (task.point) {
        const RVert v = prepare(ga);
        Frag f;
        for (int i = 0; i < 4; ++i) f.c[i] = static_cast<int>(v.c[i]);
        f.z = std::clamp<int64_t>(v.z, 0, 65535);
        f.fog = static_cast<int>(v.fog);
        f.through = v.through;
        f.u = v.q != 0 ? static_cast<float>(v.s / v.q) : 0.0f;
        f.v = v.q != 0 ? static_cast<float>(v.t / v.q) : 0.0f;
        f.linear = linear;
        f.level = f.frac = 0;
        shade(ctx, task.x0, task.y0, f, pixels);
        return;
    }
    const int64_t x0 = ga.x16, y0 = ga.y16, x1 = gb.x16, y1 = gb.y16;
    const int64_t dx = x1 - x0, dy = y1 - y0;
    const bool xmajor = std::llabs(dx) > std::llabs(dy);
    const int64_t major_len = xmajor ? std::llabs(dx) : std::llabs(dy);
    const int64_t sign = xmajor ? (dx >= 0 ? 1 : -1) : (dy >= 0 ? 1 : -1);
    // Precompute colour/depth/fog gradients (14 fraction bits per subpixel).
    int64_t grad_c[4] = {0, 0, 0, 0}, grad_z = 0, grad_fog = 0;
    if (major_len > 0) {
        int e = 0;
        const int64_t q = ge_setup_recip(static_cast<uint64_t>(major_len), e);
        const int sh = e + 2;
        for (int i = 0; i < 4; ++i)
            grad_c[i] = ((static_cast<int64_t>(ch(gb.rgba, i)) - ch(ga.rgba, i)) * q) >> sh;
        grad_z = (static_cast<int64_t>(gb.z) - ga.z) * q >> sh;
        grad_fog = (static_cast<int64_t>(gb.fog8) - ga.fog8) * q >> sh;
    }
    const int64_t ca[4] = {static_cast<int64_t>(ch(ga.rgba, 0)), static_cast<int64_t>(ch(ga.rgba, 1)),
                           static_cast<int64_t>(ch(ga.rgba, 2)), static_cast<int64_t>(ch(ga.rgba, 3))};
    const RVert pa = prepare(ga), pb = prepare(gb);
    const bool textured = ctx.tex != nullptr && !ctx.state.clear_mode;
    for (int py = lo_y; py < hi_y; ++py) {
        for (int px = lo_x; px < hi_x; ++px) {
            const int64_t cx = 16 * static_cast<int64_t>(px) + 8;
            const int64_t cy = 16 * static_cast<int64_t>(py) + 8;
            const int64_t ax = x0 - cx, ay = y0 - cy, bx = x1 - cx, by = y1 - cy;
            if (std::llabs(dx * ay - dy * ax) > 8 * major_len) continue;  // the whole line misses the diamond
            // A line whose end point lies inside (or on the allowed boundary
            // of) the end diamond does not light that diamond.
            const int64_t de = std::llabs(bx) + std::llabs(by);
            if (de < 8) continue;
            if (de == 8 && (xmajor ? (by < 0) : (bx < 0))) continue;
            // Closed diamond intersection: all four |X|+|Y| <= 8 planes.
            long double tlo = 0.0L, thi = 1.0L;
            bool feasible = true;
            const int64_t sgn[4][2] = {{1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
            for (const auto& k : sgn) {
                const int64_t A = k[0] * dx + k[1] * dy;
                const int64_t B = 8 - (k[0] * ax + k[1] * ay);
                if (A == 0) {
                    if (B < 0) { feasible = false; break; }
                } else if (A > 0) {
                    const long double t = static_cast<long double>(B) / static_cast<long double>(A);
                    if (t < thi) thi = t;
                } else {
                    const long double t = static_cast<long double>(B) / static_cast<long double>(A);
                    if (t > tlo) tlo = t;
                }
            }
            if (!feasible || tlo > thi + 1e-12L) continue;
            if (thi < 0.0L || tlo > 1.0L) continue;
            if (tlo < 0.0L) tlo = 0.0L;
            if (thi > 1.0L) thi = 1.0L;
            if (tlo > thi + 1e-12L) continue;
            // Interior (D < 8) at any t in [0,1]?
            auto dist_at = [&](long double t) {
                return std::fabs(static_cast<long double>(ax) + dx * t) +
                       std::fabs(static_cast<long double>(ay) + dy * t);
            };
            // Distance is convex; minimum lies at 0, 1, or X=0 / Y=0 crossings.
            long double tmin = 1e30L, dmin = 1e30L;
            const long double cand[4] = {
                std::max(0.0L, tlo), std::min(1.0L, thi),
                std::max(0.0L, (tlo + thi) * 0.5L), 0.5L};
            auto check_t = [&](long double t) {
                if (t < -1e-12L || t > 1.0L + 1e-12L) return;
                if (t < 0.0L) t = 0.0L;
                if (t > 1.0L) t = 1.0L;
                const long double d = dist_at(t);
                if (d < dmin) dmin = d;
                if (d < 8.0L - 1e-9L) tmin = t;
            };
            for (long double t : cand) check_t(t);
            if (dx != 0) check_t(-static_cast<long double>(ax) / static_cast<long double>(dx));
            if (dy != 0) check_t(-static_cast<long double>(ay) / static_cast<long double>(dy));
            (void)tmin;
            if (dmin < 8.0L - 1e-9L) {
                // lit
            } else {
                // Boundary-only contact: allowed upper half (x-major) or left half (y-major).
                bool boundary_ok = false;
                auto check_b = [&](long double t) {
                    if (t < -1e-12L || t > 1.0L + 1e-12L) return;
                    if (t < 0.0L) t = 0.0L;
                    if (t > 1.0L) t = 1.0L;
                    const long double X = ax + dx * t, Y = ay + dy * t;
                    const long double d = std::fabs(X) + std::fabs(Y);
                    if (std::fabs(d - 8.0L) > 1e-9L) return;
                    if (xmajor ? (Y < -1e-9L) : (X < -1e-9L)) boundary_ok = true;
                };
                check_b(tlo);
                check_b(thi);
                if (tlo < thi) check_b((tlo + thi) * 0.5L);
                if (!boundary_ok) continue;
            }
            int64_t walk = xmajor ? sign * (cx - x0) : sign * (cy - y0);
            Frag f;
            for (int i = 0; i < 4; ++i) {
                const int64_t v = (ca[i] * 16384 + grad_c[i] * walk) >> 14;
                f.c[i] = static_cast<int>(std::clamp<int64_t>(v, 0, 255));
            }
            f.z = std::max<int64_t>((static_cast<int64_t>(ga.z) * 16384 + grad_z * walk) >> 14, 0);
            f.fog = static_cast<int>(std::clamp<int64_t>((static_cast<int64_t>(ga.fog8) * 16384 + grad_fog * walk) >> 14, 0, 255));
            f.through = ga.through;
            f.u = f.v = 0.0f;
            if (textured) {
                const double frac = major_len ? static_cast<double>(walk) / static_cast<double>(major_len) : 0.0;
                const double qv = pa.q + (pb.q - pa.q) * frac;
                const double sv = pa.s + (pb.s - pa.s) * frac;
                const double tv = pa.t + (pb.t - pa.t) * frac;
                if (qv > 0.0) {
                    const float rq = ge_recip(f24(static_cast<float>(qv)));
                    f.u = static_cast<float>(uv_product(sv * rq));
                    f.v = static_cast<float>(uv_product(tv * rq));
                } else {
                    f.u = f.v = 1.0f - 1.0f / 65536.0f;
                }
            }
            f.linear = linear;
            f.level = 0;
            f.frac = 0;
            shade(ctx, px, py, f, pixels);
        }
    }
}

SoftRaster::LineTask SoftRaster::build_point_task(const DrawCtx& ctx, const GeVertex& a) const {
    LineTask t;
    t.ctx = &ctx;
    t.lod = lod_of(ctx.state);
    t.a = a;
    t.point = true;
    t.x0 = a.x16 >> 4;
    t.y0 = a.y16 >> 4;
    const bool visible = in_scissor(ctx.state, t.x0, t.y0);
    t.x1 = t.x0 + visible;
    t.y1 = t.y0 + visible;
    return t;
}

// Clip-space vertices (draw() path): the GE's float24 viewport math is not reproduced, see reconstruct().
void SoftRaster::draw(Primitive prim, const Vertex* v, uint32_t n) {
    flush_pending();
    ++stats_.draws;
    const DrawCtx ctx = make_ctx();
    std::vector<TriTask> tris;
    const auto triangle = [&](uint32_t a, uint32_t b, uint32_t c) {
        emit_clip_triangle(ctx, v[a], v[b], v[c], tris, stats_.triangles);
    };
    const auto line = [&](const LineTask& t) {
        render_line_task(t, t.x0, t.x1, t.y0, t.y1, stats_.pixels_written);
    };
    const auto by_tile = [&](const auto& t, auto&& render) {  // rows never exceed a tile
        for (int x = t.x0 & -kTileW; x < t.x1; x += kTileW) render(t, x, x + kTileW, t.y0, t.y1);
    };
    switch (prim) {
    case Primitive::Points:
        for (uint32_t i = 0; i < n; ++i)
            if (v[i].w >= kMinW) line(build_point_task(ctx, reconstruct(v[i])));
        break;
    case Primitive::Lines:
        for (uint32_t i = 0; i + 1 < n; i += 2) line(build_line_task(ctx, reconstruct(v[i]), reconstruct(v[i + 1])));
        break;
    case Primitive::LineStrip:
        for (uint32_t i = 0; i + 1 < n; ++i) line(build_line_task(ctx, reconstruct(v[i]), reconstruct(v[i + 1])));
        break;
    case Primitive::Triangles:
        for (uint32_t i = 0; i + 2 < n; i += 3) triangle(i, i + 1, i + 2);
        break;
    case Primitive::TriangleStrip:
        for (uint32_t i = 2; i < n; ++i) triangle(i - 1 - !(i & 1u), i - 1 - (i & 1u), i);
        break;
    case Primitive::TriangleFan:
        for (uint32_t i = 2; i < n; ++i) triangle(0, i - 1, i);
        break;
    case Primitive::Sprites:
        for (uint32_t i = 0; i + 1 < n; i += 2) {
            SpriteTask t;
            ++stats_.triangles;
            if (build_sprite_task(ctx, reconstruct(v[i]), reconstruct(v[i + 1]), t))
                by_tile(t, [&](const SpriteTask& k, int x0, int x1, int y0, int y1) {
                    render_sprite_task(k, x0, x1, y0, y1, stats_.pixels_written);
                });
        }
        break;
    }
    for (const TriTask& t : tris)
        by_tile(t, [&](const TriTask& k, int x0, int x1, int y0, int y1) {
            render_tri_task(k, x0, x1, y0, y1, stats_.pixels_written);
        });
}

// A loop whose jobs may still be added while it runs, shared by the caller and up to `helpers` threads.
// The state is one word (epoch, jobs added, jobs taken), so a helper that wakes late cannot take a job of a
// later loop with stale numbers.
struct SoftRaster::Pool {
    std::mutex m;
    std::condition_variable wake;
    std::vector<std::thread> workers;
    std::function<void(uint32_t)> fn;
    std::atomic<uint64_t> state{0};  // epoch << 48 | added << 24 | taken
    std::atomic<uint32_t> finished{0}, helpers{0}, sleeping{0};
    bool stop = false;

    static uint32_t added(uint64_t s) { return static_cast<uint32_t>(s >> 24) & 0xFFFFFFu; }
    static uint32_t taken(uint64_t s) { return static_cast<uint32_t>(s) & 0xFFFFFFu; }

    bool run_one() {
        uint64_t s = state.load(std::memory_order_acquire);
        while (taken(s) < added(s)) {
            if (state.compare_exchange_weak(s, s + 1, std::memory_order_acq_rel)) {
                fn(taken(s));
                finished.fetch_add(1, std::memory_order_release);
                return true;
            }
        }
        return false;
    }

    void worker_main(uint32_t index) {
        for (uint32_t idle = 0;;) {
            if (index < helpers.load(std::memory_order_relaxed) && run_one()) {
                idle = 0;
                continue;
            }
            // Stages follow each other within microseconds: look again for a while before sleeping.
            if (++idle < 2000) {
                pause();
                continue;
            }
            std::unique_lock<std::mutex> lk(m);
            sleeping.fetch_add(1);
            wake.wait(lk, [&] {
                const uint64_t s = state.load();
                return stop || (index < helpers.load() && taken(s) < added(s));
            });
            sleeping.fetch_sub(1);
            if (stop) return;
            idle = 0;
        }
    }

    static void pause() {
#ifdef GT_SOFTRASTER_SSE2
        _mm_pause();
#else
        std::this_thread::yield();
#endif
    }

    void begin(uint32_t threads, std::function<void(uint32_t)> f) {
        fn = std::move(f);
        finished.store(0, std::memory_order_relaxed);
        helpers.store(threads - 1, std::memory_order_relaxed);
        state.store(((state.load() >> 48) + 1) << 48, std::memory_order_release);
        while (workers.size() < threads - 1)
            workers.emplace_back([this, i = static_cast<uint32_t>(workers.size())] { worker_main(i); });
    }
    void add(uint32_t jobs) {
        state.fetch_add(static_cast<uint64_t>(jobs) << 24);
        if (sleeping.load() == 0) return;
        { std::lock_guard<std::mutex> lk(m); }  // a thread about to sleep sees the jobs or the wake-up
        if (jobs == 1) wake.notify_one();
        else wake.notify_all();
    }
    // Helps until every job added is done.
    void finish() {
        while (run_one()) {}
        const uint32_t total = added(state.load());
        for (uint32_t spins = 0; finished.load(std::memory_order_acquire) != total; ++spins) {
            if (spins < 2000) pause();
            else std::this_thread::yield();
        }
    }

    ~Pool() {
        {
            std::lock_guard<std::mutex> lk(m);
            stop = true;
        }
        wake.notify_all();
        for (std::thread& th : workers) th.join();
    }
};

uint32_t SoftRaster::thread_count() const {
    const uint32_t n = max_threads_ != 0 ? max_threads_ : std::thread::hardware_concurrency();
    return std::clamp(n, 1u, 64u);
}

void SoftRaster::Chunk::reset() {
    items.clear();
    raw.clear();
    clear_descs.clear();
    vertices = 0;
    tris.clear();
    sprites.clear();
    lines.clear();
    clears.clear();
    for (const uint32_t t : used_tiles) tiles[t].clear();
    used_tiles.clear();
    primitives = area = 0;
}

SoftRaster::DrawItem& SoftRaster::push_item(Primitive prim, uint32_t n) {
    if (!chunk_open_ && chunk_count_ == kMaxChunks) flush_pending();
    if (!ctx_valid_) {
        // Tiles are independent only while a pixel's depth lives at one place.
        DrawCtx ctx = make_ctx();
        if (!ctx_pool_.empty() && (ctx_pool_.back().depth.addr != ctx.depth.addr ||
                                   ctx_pool_.back().depth.stride != ctx.depth.stride))
            flush_pending();
        ctx_pool_.push_back(std::move(ctx));
        ctx_valid_ = true;
    }
    if (!chunk_open_) {
        chunks_[chunk_count_++].reset();
        chunk_open_ = true;
    }
    Chunk& chunk = chunks_[chunk_count_ - 1];
    chunk.vertices += n;
    DrawItem& it = chunk.items.emplace_back();
    it.prim = prim;
    it.count = n;
    it.ctx = &ctx_pool_.back();
    it.lod = lod_of(state_);
    return it;
}

// Hands the open chunk to the pool.
void SoftRaster::publish_chunk() {
    chunk_open_ = false;
    if (chunk_count_ == 1) {
        if (!pool_) pool_ = std::make_unique<Pool>();
        pool_->begin(thread_count(), [this](uint32_t c) { set_up_chunk(chunks_[c]); });
    }
    pool_->add(1);
}

void SoftRaster::draw_ge(Primitive prim, const GeVertex* v, uint32_t n) {
    ++stats_.draws;
    DrawItem& it = push_item(prim, n);
    Chunk& chunk = chunks_[chunk_count_ - 1];
    it.first = static_cast<uint32_t>(chunk.raw.size());
    chunk.raw.insert(chunk.raw.end(), v, v + n);
    if (chunk.vertices >= kChunkVertices) publish_chunk();
}

void SoftRaster::draw_ge_source(Primitive prim, const GeVertexSource* source, uint32_t n) {
    ++stats_.draws;
    push_item(prim, n).source = source;
    if (chunks_[chunk_count_ - 1].vertices >= kChunkVertices) publish_chunk();
}

void SoftRaster::clear(const ClearDesc& desc) {
    ++stats_.clears;
    DrawItem& it = push_item(Primitive::Sprites, 0);
    Chunk& chunk = chunks_[chunk_count_ - 1];
    it.first = DrawItem::kClear | static_cast<uint32_t>(chunk.clear_descs.size());
    chunk.clear_descs.push_back(desc);
}

void SoftRaster::set_up_chunk(Chunk& chunk) const {
    for (const DrawItem& item : chunk.items) set_up(item, chunk);
}

// Transforms the vertices of one draw and turns its primitives into tasks.
void SoftRaster::set_up(const DrawItem& item, Chunk& out) const {
    const DrawCtx& ctx = *item.ctx;
    const size_t tris = out.tris.size(), sprites = out.sprites.size(), lines = out.lines.size(), clears = out.clears.size();
    const uint32_t n = item.count;
    if (item.first & DrawItem::kClear) {
        ClearTask& t = out.clears.emplace_back();
        const GeState& s = ctx.state;
        t.ctx = &ctx;
        t.desc = out.clear_descs[item.first & ~DrawItem::kClear];
        t.x0 = std::max(0, s.scissor_x0);
        t.x1 = std::min(static_cast<int>(fb_stride_), s.scissor_x1);
        t.y0 = std::max(0, s.scissor_y0);
        t.y1 = s.scissor_y1;
    }
    const GeVertex* v = out.raw.data() + item.first;
    if (item.source != nullptr) {
        if (out.decoded.size() < n) out.decoded.resize(n);
        item.source->decode(out.decoded.data());
        v = out.decoded.data();
    }
    if (n != 0) switch (item.prim) {
    case Primitive::Points:
        for (uint32_t i = 0; i < n; ++i) out.lines.push_back(build_point_task(ctx, v[i]));
        break;
    case Primitive::Lines:
        for (uint32_t i = 0; i + 1 < n; i += 2) out.lines.push_back(build_line_task(ctx, v[i], v[i + 1]));
        break;
    case Primitive::LineStrip:
        for (uint32_t i = 0; i + 1 < n; ++i) out.lines.push_back(build_line_task(ctx, v[i], v[i + 1]));
        break;
    case Primitive::Triangles:
    case Primitive::TriangleStrip:
    case Primitive::TriangleFan: {
        out.prepared.clear();
        for (uint32_t i = 0; i < n; ++i) out.prepared.push_back(tri_vertex(ctx, v[i]));
        const TriVertex* p = out.prepared.data();
        const auto emit = [&](uint32_t a, uint32_t b, uint32_t c) {
            emit_ge_triangle(ctx, p[a], p[b], p[c], out.tris, out.primitives);
        };
        if (item.prim == Primitive::Triangles)
            for (uint32_t i = 0; i + 2 < n; i += 3) emit(i, i + 1, i + 2);
        else if (item.prim == Primitive::TriangleFan)
            for (uint32_t i = 2; i < n; ++i) emit(0, i - 1, i);
        else
            for (uint32_t i = 2; i < n; ++i) emit(i - 1 - !(i & 1u), i - 1 - (i & 1u), i);
        break;
    }
    case Primitive::Sprites:
        for (uint32_t i = 0; i + 1 < n; i += 2) {
            SpriteTask t;
            ++out.primitives;
            if (build_sprite_task(ctx, v[i], v[i + 1], t)) out.sprites.push_back(t);
        }
        break;
    }
    const uint32_t cols = tile_columns();
    const auto bin = [&](auto& tasks, size_t from, TaskKind kind) {
        for (size_t k = from; k < tasks.size(); ++k) {
            auto& t = tasks[k];
            t.lod = item.lod;
            if (t.x0 >= t.x1 || t.y0 >= t.y1) continue;
            out.area += static_cast<uint64_t>(t.x1 - t.x0) * static_cast<uint64_t>(t.y1 - t.y0);
            const uint32_t ref = static_cast<uint32_t>(k) * 4 + static_cast<uint32_t>(kind);
            for (int ty = t.y0 / kTileH; ty <= (t.y1 - 1) / kTileH; ++ty)
                for (int tx = t.x0 / kTileW; tx <= (t.x1 - 1) / kTileW; ++tx) {
                    const uint32_t tile = static_cast<uint32_t>(ty) * cols + static_cast<uint32_t>(tx);
                    if (tile >= out.tiles.size()) out.tiles.resize(tile + 1);
                    if (out.tiles[tile].empty()) out.used_tiles.push_back(tile);
                    out.tiles[tile].push_back(ref);
                }
        }
    };
    bin(out.tris, tris, TaskKind::Triangle);
    bin(out.sprites, sprites, TaskKind::Sprite);
    bin(out.lines, lines, TaskKind::Line);
    bin(out.clears, clears, TaskKind::Clear);
}

void SoftRaster::render_tile(uint32_t tile, uint64_t& pixels) const {
    const int x0 = static_cast<int>(tile % tile_columns()) * kTileW, x1 = x0 + kTileW;
    const int y0 = static_cast<int>(tile / tile_columns()) * kTileH, y1 = y0 + kTileH;
    for (size_t c = 0; c < chunk_count_; ++c) {
        const Chunk& chunk = chunks_[c];
        if (tile >= chunk.tiles.size()) continue;
        for (const uint32_t ref : chunk.tiles[tile]) {
            switch (static_cast<TaskKind>(ref & 3u)) {
            case TaskKind::Triangle: render_tri_task(chunk.tris[ref >> 2], x0, x1, y0, y1, pixels); break;
            case TaskKind::Sprite: render_sprite_task(chunk.sprites[ref >> 2], x0, x1, y0, y1, pixels); break;
            case TaskKind::Line: render_line_task(chunk.lines[ref >> 2], x0, x1, y0, y1, pixels); break;
            case TaskKind::Clear: render_clear_task(chunk.clears[ref >> 2], x0, x1, y0, y1); break;
            }
        }
    }
}

// Draws the batch. Its primitives are set up first, partly while the batch was still being collected; then
// the tiles are drawn. A tile is drawn by one thread in drawing order, so the picture does not depend on
// the thread count.
void SoftRaster::flush_pending() {
    if (chunk_count_ == 0) return;
    if (chunk_count_ == 1 && chunk_open_) {
        set_up_chunk(chunks_[0]);
    } else {
        if (chunk_open_) publish_chunk();
        pool_->finish();
    }
    uint64_t area = 0;
    uint32_t tile_count = 0;
    for (size_t c = 0; c < chunk_count_; ++c) {
        const Chunk& chunk = chunks_[c];
        stats_.triangles += chunk.primitives;
        area += chunk.area;
        for (const uint32_t t : chunk.used_tiles) tile_count = std::max(tile_count, t + 1);
    }
    std::atomic<uint64_t> pixels{0};
    const auto tile = [&](uint32_t t) {
        uint64_t n = 0;
        render_tile(t, n);
        if (n != 0) pixels.fetch_add(n, std::memory_order_relaxed);
    };
    if (area <= 4096 || thread_count() == 1) {
        for (uint32_t t = 0; t < tile_count; ++t) tile(t);
    } else {
        if (!pool_) pool_ = std::make_unique<Pool>();
        pool_->begin(thread_count(), tile);
        pool_->add(tile_count);
        pool_->finish();
    }
    stats_.pixels_written += pixels;
    chunk_count_ = 0;
    chunk_open_ = false;
    ctx_pool_.clear();
    ctx_valid_ = false;
}

void SoftRaster::after_fork() { (void)pool_.release(); }

SoftRaster::~SoftRaster() = default;

SoftRaster::SoftRaster(const GuestView& guest) : guest_(guest) {
    load_default_recip_tables();
}

void SoftRaster::present(uint32_t disp_addr, uint32_t disp_stride, PixelFormat format) {
    flush_pending();
    present_buf_ = read_framebuffer(disp_addr, disp_stride, format);
}

void SoftRaster::render_clear_task(const ClearTask& t, int tx0, int tx1, int ty0, int ty1) const {
    const ClearDesc& d = t.desc;
    const Surface &fb = t.ctx->fb, &depth = t.ctx->depth;
    const int x0 = std::max(t.x0, tx0), x1 = std::min(t.x1, tx1);
    const int y0 = std::max(t.y0, ty0), y1 = std::min(t.y1, ty1);
    if (x0 >= x1 || y0 >= y1) return;
    const size_t width = static_cast<size_t>(x1 - x0);
    const uint32_t mask = (d.color ? 7u : 0u) | (d.alpha ? 8u : 0u);
    const uint16_t z16 = static_cast<uint16_t>(std::clamp(static_cast<int>(std::lround(d.depth_value * 65535.0f)), 0, 65535));
    // True when the row's pixels lie in one mapping.
    const auto mapped = [](const Surface& s, uint32_t row) {
        return s.base != nullptr && static_cast<uint64_t>(row + 1u) * s.stride * s.bytes <= s.avail;
    };
    for (int y = y0; y < y1; ++y) {
        const uint32_t row = static_cast<uint32_t>(y);
        if (mask != 0) {
            uint8_t* p = mapped(fb, row) ? fb.base + (static_cast<size_t>(row) * fb.stride + static_cast<size_t>(x0)) * fb.bytes
                                         : nullptr;
            if (p != nullptr && fb_format_ == PixelFormat::Rgba8888 && mask == 0xFu) {
                fill_row(p, d.rgba, width);
            } else if (p != nullptr && fb_format_ == PixelFormat::Rgba5551 && mask == 0xFu) {
                fill_row(p, static_cast<uint16_t>((ch(d.rgba, 0) >> 3) | ((ch(d.rgba, 1) >> 3) << 5) |
                                                  ((ch(d.rgba, 2) >> 3) << 10) | ((ch(d.rgba, 3) >> 7) << 15)), width);
            } else {
                for (int x = x0; x < x1; ++x)
                    if (uint8_t* q = fb.at(x, y)) write_pixel(q, d.rgba, mask);
            }
        }
        if (d.depth) {
            const uint32_t depth_row = depth.swizzled ? detail::swizzle_depth_y(row) : row;
            if (mapped(depth, depth_row)) {
                uint8_t* p = depth.base + static_cast<size_t>(depth_row) * depth.stride * 2u;
                for (int x = x0; x < x1;) {  // runs inside one swizzle block
                    const int end = std::min(x1, (x | 15) + 1);
                    const uint32_t at = depth.swizzled ? detail::swizzle_depth_x(static_cast<uint32_t>(x)) : static_cast<uint32_t>(x);
                    fill_row(p + at * 2u, z16, static_cast<size_t>(end - x));
                    x = end;
                }
            } else {
                for (int x = x0; x < x1; ++x)
                    if (uint8_t* q = depth.at(x, y)) std::memcpy(q, &z16, 2);
            }
        }
    }
}

void SoftRaster::copy(const CopyDesc& d) {
    flush_pending();
    auto it = textures_.find(d.src);
    if (it == textures_.end()) return;
    const Texture& t = *it->second;
    Surface fb;
    fb.init(guest_, fb_addr_, fb_stride_, bpp(fb_format_));
    for (uint32_t j = 0; j < d.height; ++j) {
        const uint32_t sy = d.flip_y ? d.src_y + d.height - 1 - j : d.src_y + j;
        if (sy >= t.height) continue;
        for (uint32_t i = 0; i < d.width; ++i) {
            const uint32_t sx = d.src_x + i;
            const int x = d.dst_x + static_cast<int>(i), y = d.dst_y + static_cast<int>(j);
            if (sx >= t.width || x < 0 || y < 0 || static_cast<uint32_t>(x) >= fb_stride_) continue;
            if (uint8_t* p = fb.at(x, y)) write_pixel(p, t.texels[sy * t.width + sx], 0xFu);
        }
    }
}

std::vector<uint32_t> SoftRaster::read_framebuffer(uint32_t addr, uint32_t stride, PixelFormat format,
                                                   uint32_t width, uint32_t height) const {
    const_cast<SoftRaster*>(this)->flush_pending();
    std::vector<uint32_t> img(static_cast<size_t>(width) * height, 0xFF000000u);
    const uint32_t b = bpp(format);
    SoftRaster view(guest_);
    view.fb_format_ = format;
    addr = canonical(addr);
    for (uint32_t y = 0; y < height; ++y)
        for (uint32_t x = 0; x < width; ++x)
            if (const uint8_t* p = guest_.ptr(addr + (y * stride + x) * b, b))
                img[y * width + x] = view.read_pixel(p) | 0xFF000000u;
    return img;
}

} // namespace gt::ge
