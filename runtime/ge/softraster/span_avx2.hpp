// Rows of the common pixel state (DrawCtx::fast_tex0), eight pixels at a time with AVX2. Included by
// softraster.cpp only. The results are those of shade_fast(), bit for bit:
//   - planes are linear, so when a row's end values fit 32 bits every pixel's does (Rows::fits);
//   - the GE truncates its float products: float multiplies run in round-toward-zero mode;
//   - blocks start at multiples of 8, inside one tile and one 16-pixel depth block.
// MIT licensed; own code.
#pragma once

#if defined(__GNUC__) && !defined(__clang__) && defined(__x86_64__)
#define GT_SPAN_AVX2 1
#include <immintrin.h>

#pragma GCC push_options
#pragma GCC target("avx2,popcnt")

namespace gt::ge::detail {

struct SpanLevel {
    int32_t offset, log2_w, mask_u, mask_v;  // mask: wrap mask, or the last texel when clamping
    float scale_u, scale_v;                  // size * 16
};

struct SpanState {
    // texture (texels == nullptr: untextured)
    const uint32_t* texels = nullptr;
    SpanLevel levels[8];
    bool clamp_u = false, clamp_v = false, double_color = false, use_alpha = false;
    // tests
    bool alpha_test = false, depth_test = false, depth_write = false;
    uint8_t alpha_func = 1, depth_func = 1;
    int32_t alpha_ref = 0, alpha_mask = 0xFF, zmin = 0, zmax = 65535;
    // colour
    bool fog = false, blend = false, dither = false, rgba8888 = false;
    uint8_t blend_src = 0, blend_dst = 0;
    int32_t fog_color[3] = {}, fix_src[3] = {}, fix_dst[3] = {};
    int8_t dither_matrix[16] = {};
};

// Sampler choice of four neighbouring pixels.
struct SpanLod {
    int level = 0, next = 0, frac = 0;
    bool linear = false;
};

// The planes of one primitive as 32-bit values per pixel step.
class Rows {
public:
    enum { R, G, B, A, Z, Fog, S, T, Q, kPlanes };

    // value: the plane at pixel (x0, y); step: per pixel to the right.
    struct Values {
        int64_t at[kPlanes], step[kPlanes];
    };

    Rows(const SpanState& s, const float (&uv_scale)[3], const int64_t (&step)[kPlanes], bool depth_range, bool q_const, bool q_pos,
         float r_const)
        : s_(s), depth_range_(depth_range), q_const_(q_const), q_pos_(q_pos), planes_(s.texels == nullptr ? S : kPlanes),
          recip_const_(_mm256_set1_ps(r_const)) {
        const __m256i lanes = _mm256_setr_epi32(0, 1, 2, 3, 4, 5, 6, 7);
        for (int i = 0; i < planes_; ++i) {
            lane_[i] = _mm256_mullo_epi32(_mm256_set1_epi32(static_cast<int32_t>(step[i])), lanes);
            block_[i] = _mm256_set1_epi32(static_cast<int32_t>(static_cast<uint32_t>(step[i]) * 8u));
        }
        for (int i = 0; i < 3; ++i) scale_[i] = _mm256_set1_ps(uv_scale[i]);
    }
    Rows(const Rows&) = delete;
    Rows& operator=(const Rows&) = delete;

    // Draws pixels first..last of row y. at: plane values at the first pixel's block start (first & ~7),
    // modulo 2^32. fb/depth: the row's pixel at that block start (depth already swizzled per 16 pixels by
    // depth_at). lods[k]: choice for the pixels (first & ~7) + 4k ...
    template <class DepthAt>
    uint32_t draw(int y, int first, int last, const int32_t (&at)[kPlanes], uint8_t* fb_row, DepthAt&& depth_at,
                  const SpanLod* lods) {
        __m256i v[kPlanes];
        for (int i = 0; i < planes_; ++i) v[i] = _mm256_add_epi32(_mm256_set1_epi32(at[i]), lane_[i]);
        const __m256i lanes = _mm256_setr_epi32(0, 1, 2, 3, 4, 5, 6, 7);
        const __m256i dither = s_.dither ? dither_row(y) : _mm256_setzero_si256();
        uint32_t drawn = 0;
        const unsigned csr = _mm_getcsr();
        _mm_setcsr(csr | _MM_ROUND_TOWARD_ZERO);
        for (int x = first & ~7; x <= last; x += 8, lods += 2) {
            __m256i live = _mm256_and_si256(
                _mm256_cmpgt_epi32(lanes, _mm256_set1_epi32(first - x - 1)),
                _mm256_cmpgt_epi32(_mm256_set1_epi32(last - x + 1), lanes));
            drawn += block(live, v, x, fb_row, depth_at, lods, dither);
            for (int i = 0; i < planes_; ++i) v[i] = _mm256_add_epi32(v[i], block_[i]);
        }
        _mm_setcsr(csr);
        return drawn;
    }

private:
    static __m256i compare(uint8_t func, __m256i a, __m256i b) {
        const __m256i ones = _mm256_set1_epi32(-1);
        switch (func & 7u) {
        case 0: return _mm256_setzero_si256();
        case 1: return ones;
        case 2: return _mm256_cmpeq_epi32(a, b);
        case 3: return _mm256_xor_si256(_mm256_cmpeq_epi32(a, b), ones);
        case 4: return _mm256_cmpgt_epi32(b, a);
        case 5: return _mm256_xor_si256(_mm256_cmpgt_epi32(a, b), ones);
        case 6: return _mm256_cmpgt_epi32(a, b);
        default: return _mm256_xor_si256(_mm256_cmpgt_epi32(b, a), ones);
        }
    }
    static __m256i clamp_byte(__m256i v) {
        return _mm256_min_epi32(_mm256_max_epi32(v, _mm256_setzero_si256()), _mm256_set1_epi32(255));
    }
    static bool none(__m256i mask) { return _mm256_testz_si256(mask, mask); }

    __m256i dither_row(int y) const {
        const int8_t* d = s_.dither_matrix + (y & 3) * 4;
        return _mm256_setr_epi32(d[0], d[1], d[2], d[3], d[0], d[1], d[2], d[3]);
    }

    template <class DepthAt>
    GT_FORCEINLINE uint32_t block(__m256i live, const __m256i* v, int x, uint8_t* fb_row, DepthAt&& depth_at,
                                  const SpanLod* lods, __m256i dither) const {
        const __m256i byte = _mm256_set1_epi32(255);
        __m256i z = _mm256_max_epi32(_mm256_srai_epi32(v[Z], 14), _mm256_setzero_si256());
        if (depth_range_)
            live = _mm256_andnot_si256(_mm256_or_si256(_mm256_cmpgt_epi32(_mm256_set1_epi32(s_.zmin), z),
                                                       _mm256_cmpgt_epi32(z, _mm256_set1_epi32(s_.zmax))), live);
        z = _mm256_min_epi32(z, _mm256_set1_epi32(65535));
        __m128i* zp = nullptr;
        __m128i old_z = _mm_setzero_si128();
        if (s_.depth_test) {
            zp = reinterpret_cast<__m128i*>(depth_at(x));
            old_z = _mm_loadu_si128(zp);
            live = _mm256_and_si256(live, compare(s_.depth_func, z, _mm256_cvtepu16_epi32(old_z)));
        }
        if (none(live)) return 0;

        __m256i c[4];
        for (int i = 0; i < 4; ++i) c[i] = clamp_byte(_mm256_srai_epi32(v[i], 14));
        if (s_.texels != nullptr) {
            const __m256i t = sample(v, lods);
            const __m256i one = _mm256_set1_epi32(1);
            const __m256i texel[4] = {_mm256_and_si256(t, byte), _mm256_and_si256(_mm256_srli_epi32(t, 8), byte),
                                      _mm256_and_si256(_mm256_srli_epi32(t, 16), byte), _mm256_srli_epi32(t, 24)};
            for (int i = 0; i < 3; ++i) {  // at most 256 * 255: 16-bit products
                const __m256i p = _mm256_mullo_epi16(_mm256_add_epi32(c[i], one), texel[i]);
                c[i] = s_.double_color ? _mm256_min_epi32(_mm256_srli_epi32(p, 7), byte) : _mm256_srli_epi32(p, 8);
            }
            if (s_.use_alpha)
                c[A] = _mm256_srli_epi32(_mm256_mullo_epi16(_mm256_add_epi32(c[A], one), texel[A]), 8);
        }
        if (s_.alpha_test) {
            const __m256i mask = _mm256_set1_epi32(s_.alpha_mask);
            live = _mm256_and_si256(live, compare(s_.alpha_func, _mm256_and_si256(c[A], mask),
                                                  _mm256_set1_epi32(s_.alpha_ref & s_.alpha_mask)));
            if (none(live)) return 0;
        }
        if (s_.fog) {
            const __m256i f = clamp_byte(_mm256_srai_epi32(v[Fog], 14)), rest = _mm256_sub_epi32(byte, f);
            for (int i = 0; i < 3; ++i) {
                const __m256i sum = _mm256_add_epi32(_mm256_mullo_epi16(c[i], f),
                                                     _mm256_mullo_epi16(_mm256_set1_epi32(s_.fog_color[i]), rest));
                c[i] = _mm256_srli_epi32(_mm256_add_epi32(sum, byte), 8);
            }
        }
        const __m128i live16 = pack16(live);
        if (s_.depth_test && s_.depth_write) {
            const __m128i nz = _mm_packus_epi32(_mm256_castsi256_si128(z), _mm256_extracti128_si256(z, 1));
            _mm_storeu_si128(zp, _mm_blendv_epi8(old_z, nz, live16));
        }
        if (s_.rgba8888) {
            __m256i* p = reinterpret_cast<__m256i*>(fb_row + static_cast<ptrdiff_t>(x) * 4);
            const __m256i old = _mm256_loadu_si256(p);
            if (s_.blend)
                blend(c, _mm256_and_si256(old, byte), _mm256_and_si256(_mm256_srli_epi32(old, 8), byte),
                      _mm256_and_si256(_mm256_srli_epi32(old, 16), byte));
            for (int i = 0; i < 3; ++i) c[i] = clamp_byte(_mm256_add_epi32(c[i], dither));
            const __m256i out = _mm256_or_si256(
                _mm256_or_si256(c[R], _mm256_slli_epi32(c[G], 8)),
                _mm256_or_si256(_mm256_slli_epi32(c[B], 16), _mm256_and_si256(old, _mm256_set1_epi32(static_cast<int>(0xFF000000u)))));
            _mm256_storeu_si256(p, _mm256_blendv_epi8(old, out, live));
        } else {
            __m128i* p = reinterpret_cast<__m128i*>(fb_row + static_cast<ptrdiff_t>(x) * 2);
            const __m128i old16 = _mm_loadu_si128(p);
            const __m256i old = _mm256_cvtepu16_epi32(old16);
            if (s_.blend) {
                const __m256i five = _mm256_set1_epi32(31);
                const auto wide = [&](__m256i v5) {
                    return _mm256_or_si256(_mm256_slli_epi32(v5, 3), _mm256_srli_epi32(v5, 2));
                };
                blend(c, wide(_mm256_and_si256(old, five)), wide(_mm256_and_si256(_mm256_srli_epi32(old, 5), five)),
                      wide(_mm256_and_si256(_mm256_srli_epi32(old, 10), five)));
            }
            for (int i = 0; i < 3; ++i) c[i] = _mm256_srli_epi32(clamp_byte(_mm256_add_epi32(c[i], dither)), 3);
            const __m256i out = _mm256_or_si256(
                _mm256_or_si256(c[R], _mm256_slli_epi32(c[G], 5)),
                _mm256_or_si256(_mm256_slli_epi32(c[B], 10), _mm256_and_si256(old, _mm256_set1_epi32(0x8000))));
            const __m128i out16 = _mm_packus_epi32(_mm256_castsi256_si128(out), _mm256_extracti128_si256(out, 1));
            _mm_storeu_si128(p, _mm_blendv_epi8(old16, out16, live16));
        }
        return static_cast<uint32_t>(_mm_popcnt_u32(static_cast<unsigned>(_mm256_movemask_ps(_mm256_castsi256_ps(live)))));
    }

    static __m128i pack16(__m256i mask) {
        return _mm_packs_epi32(_mm256_castsi256_si128(mask), _mm256_extracti128_si256(mask, 1));
    }

    // ((2c + 1)(2|f| + 1)) >> 10 with the sign of f.
    static __m256i blend_term(__m256i c, __m256i f) {
        const __m256i one = _mm256_set1_epi32(1);
        const __m256i a = _mm256_add_epi32(_mm256_slli_epi32(c, 1), one);
        const __m256i b = _mm256_add_epi32(_mm256_slli_epi32(_mm256_abs_epi32(f), 1), one);
        return _mm256_sign_epi32(_mm256_srli_epi32(_mm256_madd_epi16(a, b), 10), _mm256_or_si256(f, one));
    }
    void blend(__m256i* c, __m256i dr, __m256i dg, __m256i db) const {
        const __m256i d[3] = {dr, dg, db}, byte = _mm256_set1_epi32(255);
        const __m256i sa = c[A], sa2 = _mm256_slli_epi32(sa, 1);
        for (int i = 0; i < 3; ++i) {
            const __m256i fs = s_.blend_src == 6 ? sa2 : s_.blend_src == 2 ? sa : _mm256_set1_epi32(s_.fix_src[i]);
            const __m256i fd = s_.blend_dst == 7   ? _mm256_sub_epi32(byte, sa2)
                               : s_.blend_dst == 3 ? _mm256_sub_epi32(byte, sa)
                                                   : _mm256_set1_epi32(s_.fix_dst[i]);
            c[i] = _mm256_add_epi32(blend_term(c[i], fs), blend_term(d[i], fd));
        }
    }

    // ge_recip() of eight positive float24 values.
    static __m256 recip(__m256 w) {
        const __m256i bits = _mm256_castps_si256(w);
        const __m256i seg = _mm256_and_si256(_mm256_srli_epi32(bits, 16), _mm256_set1_epi32(127));
        const __m256i low = _mm256_and_si256(_mm256_srli_epi32(bits, 8), byte_mask());
        const __m256i b = _mm256_i32gather_epi32(span_recip_b, seg, 4), m = _mm256_i32gather_epi32(span_recip_m, seg, 4);
        const __m256i q = _mm256_srai_epi32(_mm256_add_epi32(b, _mm256_mullo_epi32(m, low)), 7);
        // q * 2^(-16 - e): subtract from the exponent field.
        const __m256i e = _mm256_sub_epi32(_mm256_and_si256(_mm256_srli_epi32(bits, 23), byte_mask()), _mm256_set1_epi32(127 - 16));
        return _mm256_castsi256_ps(_mm256_sub_epi32(_mm256_castps_si256(_mm256_cvtepi32_ps(q)), _mm256_slli_epi32(e, 23)));
    }
    static __m256i byte_mask() { return _mm256_set1_epi32(255); }

    __m256 plane_f24(__m256i raw, __m256 scale) const {
        const __m256 v = _mm256_mul_ps(_mm256_cvtepi32_ps(_mm256_srai_epi32(raw, 14)), scale);
        return _mm256_and_ps(v, _mm256_castsi256_ps(_mm256_set1_epi32(static_cast<int>(0xFFFFFF00u))));
    }

    GT_FORCEINLINE __m256i sample(const __m256i* v, const SpanLod* lods) const {
        const __m256 edge = _mm256_set1_ps(1.0f - 1.0f / 65536.0f);
        __m256 tu, tv;
        if (q_const_ && !q_pos_) {
            tu = tv = edge;
        } else {
            __m256 r = recip_const_, bad = _mm256_setzero_ps();
            if (!q_const_) {
                const __m256 q = plane_f24(v[Q], scale_[2]);
                bad = _mm256_cmp_ps(q, _mm256_setzero_ps(), _CMP_NGT_UQ);
                r = recip(q);
            }
            tu = _mm256_blendv_ps(_mm256_mul_ps(plane_f24(v[S], scale_[0]), r), edge, bad);
            tv = _mm256_blendv_ps(_mm256_mul_ps(plane_f24(v[T], scale_[1]), r), edge, bad);
        }
        const SpanLod &a = lods[0], &b = lods[1];
        const __m256i linear = halves(a.linear ? -1 : 0, b.linear ? -1 : 0);
        const __m256i c0 = at_level(tu, tv, a.level, b.level, linear);
        if ((a.frac | b.frac) == 0) return c0;
        return lerp(c0, at_level(tu, tv, a.next, b.next, linear), halves(a.frac, b.frac));
    }

    static __m256i halves(int lo, int hi) {
        return _mm256_inserti128_si256(_mm256_castsi128_si256(_mm_set1_epi32(lo)), _mm_set1_epi32(hi), 1);
    }
    static __m256 halves(float lo, float hi) {
        return _mm256_insertf128_ps(_mm256_castps128_ps256(_mm_set1_ps(lo)), _mm_set1_ps(hi), 1);
    }
    static __m256i wrap(__m256i i, bool clamp, __m256i mask) {
        if (clamp) return _mm256_min_epi32(_mm256_max_epi32(i, _mm256_setzero_si256()), mask);
        return _mm256_and_si256(i, mask);
    }

    // Nearest sampling is linear sampling without the half-texel shift and with zero fractions.
    GT_FORCEINLINE __m256i at_level(__m256 u, __m256 v, int level_lo, int level_hi, __m256i linear) const {
        const SpanLevel &a = s_.levels[level_lo], &b = s_.levels[level_hi];
        const __m256i half = _mm256_and_si256(linear, _mm256_set1_epi32(8));
        const __m256i su = _mm256_sub_epi32(_mm256_cvttps_epi32(_mm256_mul_ps(u, halves(a.scale_u, b.scale_u))), half);
        const __m256i sv = _mm256_sub_epi32(_mm256_cvttps_epi32(_mm256_mul_ps(v, halves(a.scale_v, b.scale_v))), half);
        const __m256i fraction = _mm256_and_si256(linear, _mm256_set1_epi32(15)), one = _mm256_set1_epi32(1);
        const __m256i xi = _mm256_srai_epi32(su, 4), yi = _mm256_srai_epi32(sv, 4);
        const __m256i mu = halves(a.mask_u, b.mask_u), mv = halves(a.mask_v, b.mask_v);
        const __m256i log2_w = halves(a.log2_w, b.log2_w), offset = halves(a.offset, b.offset);
        const auto row = [&](__m256i y) {
            return _mm256_add_epi32(offset, _mm256_sllv_epi32(wrap(y, s_.clamp_v, mv), log2_w));
        };
        const __m256i x0 = wrap(xi, s_.clamp_u, mu), y0 = row(yi);
        const int* texels = reinterpret_cast<const int*>(s_.texels);
        const auto fetch = [&](__m256i y, __m256i x) { return _mm256_i32gather_epi32(texels, _mm256_add_epi32(y, x), 4); };
        const __m256i c00 = fetch(y0, x0);
        if (none(linear)) return c00;
        const __m256i x1 = wrap(_mm256_add_epi32(xi, one), s_.clamp_u, mu);
        const __m256i y1 = row(_mm256_add_epi32(yi, one));
        const __m256i fu = _mm256_and_si256(su, fraction), fv = _mm256_and_si256(sv, fraction);
        return lerp(lerp(c00, fetch(y0, x1), fu), lerp(fetch(y1, x0), fetch(y1, x1), fu), fv);
    }

    // Per byte (a * (16 - w) + b * w) >> 4, w per pixel.
    static __m256i lerp(__m256i a, __m256i b, __m256i w) {
        const __m256i zero = _mm256_setzero_si256();
        const __m256i w16 = _mm256_or_si256(w, _mm256_slli_epi32(w, 16));
        const auto half = [&](__m256i x, __m256i y, __m256i f) {
            const __m256i sum = _mm256_add_epi16(_mm256_mullo_epi16(x, _mm256_sub_epi16(_mm256_set1_epi16(16), f)),
                                                 _mm256_mullo_epi16(y, f));
            return _mm256_srli_epi16(sum, 4);
        };
        return _mm256_packus_epi16(
            half(_mm256_unpacklo_epi8(a, zero), _mm256_unpacklo_epi8(b, zero), _mm256_unpacklo_epi32(w16, w16)),
            half(_mm256_unpackhi_epi8(a, zero), _mm256_unpackhi_epi8(b, zero), _mm256_unpackhi_epi32(w16, w16)));
    }

public:
    // The reciprocal's segments with 64 * b + 63 folded in; filled from the measured tables.
    alignas(32) static inline int32_t span_recip_b[128], span_recip_m[128];

private:
    const SpanState& s_;
    bool depth_range_, q_const_, q_pos_;
    int planes_;
    __m256 recip_const_, scale_[3];
    __m256i lane_[kPlanes], block_[kPlanes];
};

} // namespace gt::ge::detail

#pragma GCC pop_options
#endif
