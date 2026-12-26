#include "vfpu.hpp"
#include "vfpu_tables.hpp"

#include <bit>
#include <cmath>
#include <limits>

namespace gt_vfpu {
namespace {

constexpr std::uint32_t kSign = 0x80000000u;
constexpr std::uint32_t kExpMask = 0x7F800000u;
constexpr std::uint32_t kMantMask = 0x007FFFFFu;

constexpr std::uint32_t kPrefixConst[8] = {
    0x00000000u, 0x3F800000u, 0x40000000u, 0x3F000000u,
    0x40400000u, 0x3EAAAAABu, 0x3E800000u, 0x3E2AAAABu,
};

constexpr std::uint32_t kConstTable[32] = {
    0x00000000u, 0x7F7FFFFFu, 0x3FB504F3u, 0x3F3504F3u,
    0x3F906EBAu, 0x3F22F983u, 0x3EA2F983u, 0x3F490FDBu,
    0x3FC90FDBu, 0x40490FDBu, 0x402DF854u, 0x3FB8AA3Bu,
    0x3EDE5BD9u, 0x3F317218u, 0x40135D8Eu, 0x40C90FDBu,
    0x3F060A92u, 0x3E9A209Bu, 0x40549A78u, 0x3F5DB3D7u,
    0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u,
};

inline float f_from_bits(std::uint32_t b) noexcept { return std::bit_cast<float>(b); }
inline std::uint32_t bits_from_f(float f) noexcept { return std::bit_cast<std::uint32_t>(f); }
inline bool is_nan(std::uint32_t b) noexcept {
    return (b & kExpMask) == kExpMask && (b & kMantMask) != 0u;
}
inline bool is_subnormal(std::uint32_t b) noexcept {
    return (b & kExpMask) == 0u && (b & kMantMask) != 0u;
}
inline bool is_zero_or_subnormal(std::uint32_t b) noexcept {
    return (b & kExpMask) == 0u;
}
inline std::uint32_t flip_sign(std::uint32_t b) noexcept { return b ^ kSign; }
inline std::uint32_t clear_sign(std::uint32_t b) noexcept { return b & 0x7FFFFFFFu; }
inline std::uint32_t nan_with_sign(std::uint32_t sign) noexcept {
    return (sign & kSign) | kDefaultNan;
}
inline std::uint32_t daz(std::uint32_t b) noexcept {
    return is_subnormal(b) ? (b & kSign) : b;
}
inline std::uint32_t ftz(std::uint32_t b) noexcept {
    return is_subnormal(b) ? (b & kSign) : b;
}

std::uint32_t add_sub_lane(std::uint32_t a, std::uint32_t b, bool sub) noexcept {
    const float fa = f_from_bits(daz(a));
    const float fb = f_from_bits(daz(b));
    const float fr = sub ? (fa - fb) : (fa + fb);
    std::uint32_t r = bits_from_f(fr);
    if (is_nan(r)) return kDefaultNan;
    return ftz(r);
}

std::uint32_t mul_div_lane(std::uint32_t a, std::uint32_t b, bool div) noexcept {
    const std::uint32_t ai = daz(a);
    const std::uint32_t bi = daz(b);
    const std::uint32_t nan_sign = (ai ^ bi) & kSign;
    if (is_nan(ai) || is_nan(bi)) return nan_with_sign(nan_sign);
    const double da = static_cast<double>(f_from_bits(ai));
    const double db = static_cast<double>(f_from_bits(bi));
    const double exact = div ? (da / db) : (da * db);
    std::uint32_t r = bits_from_f(static_cast<float>(exact));
    if (is_nan(r)) return nan_with_sign(nan_sign);
    if (std::isfinite(exact)) {
        const double threshold = std::ldexp(1.0, -126) * (1.0 - std::ldexp(1.0, -25));
        if (std::fabs(exact) < threshold) return nan_sign;
    }
    return r;
}

struct PrefixResult {
    std::uint32_t bits = 0u;
    bool invalid = false;
};

inline PrefixResult apply_prefix_lane(const std::uint32_t raw[4], std::uint32_t length,
                                      std::uint32_t lane, std::uint32_t prefix) noexcept {
    PrefixResult r;
    const std::uint32_t swizzle = (prefix >> (2u * lane)) & 3u;
    const bool absolute = ((prefix >> (8u + lane)) & 1u) != 0u;
    const bool constant = ((prefix >> (12u + lane)) & 1u) != 0u;
    const bool negate = ((prefix >> (16u + lane)) & 1u) != 0u;
    if (constant) {
        r.bits = kPrefixConst[swizzle + (absolute ? 4u : 0u)];
        if (negate) r.bits = flip_sign(r.bits);
        return r;
    }
    if (swizzle >= length) {
        r.invalid = true;
        return r;
    }
    std::uint32_t bits = raw[swizzle];
    if (absolute) bits = clear_sign(bits);
    if (negate) bits = flip_sign(bits);
    r.bits = bits;
    return r;
}

void read_prefixed(const std::uint32_t *reg, std::uint32_t field, std::uint32_t length,
                   std::uint32_t prefix, std::uint32_t out[4], bool invalid[4]) noexcept {
    std::uint32_t raw[4]{};
    read_vector(reg, field, length, raw);
    for (std::uint32_t lane = 0u; lane < length; ++lane) {
        PrefixResult r = apply_prefix_lane(raw, length, lane, prefix);
        out[lane] = r.bits;
        invalid[lane] = r.invalid;
    }
    for (std::uint32_t lane = length; lane < 4u; ++lane) {
        out[lane] = 0u;
        invalid[lane] = false;
    }
}

inline std::uint32_t saturate_value(std::uint32_t bits, std::uint32_t mode) noexcept {
    if (mode == 1u) {
        const float f = f_from_bits(bits);
        if (f >= 1.0f) return 0x3F800000u;
        if (f <= 0.0f) return 0x00000000u;
        return bits;
    }
    if (mode == 3u) {
        const float f = f_from_bits(bits);
        if (f >= 1.0f) return 0x3F800000u;
        if (f <= -1.0f) return 0xBF800000u;
        return bits;
    }
    return bits;
}

inline void eat_prefixes(std::uint32_t *ctrl) noexcept {
    ctrl[0] = kIdentityPrefix;
    ctrl[1] = kIdentityPrefix;
    ctrl[2] = 0u;
}

void write_dest_vec(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t field,
                    std::uint32_t length, const std::uint32_t in[4],
                    bool saturation = true) noexcept {
    const std::uint32_t p = ctrl[2] & 0xFFFu;
    for (std::uint32_t lane = 0u; lane < length; ++lane) {
        if (((p >> (8u + lane)) & 1u) != 0u) continue;
        std::uint32_t bits = in[lane];
        if (saturation) bits = saturate_value(bits, (p >> (2u * lane)) & 3u);
        reg[vector_lane_index(field, length, lane)] = bits;
    }
    eat_prefixes(ctrl);
}

void write_dest_scalar(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t field,
                       std::uint32_t bits, bool saturation = true) noexcept {
    const std::uint32_t p = ctrl[2] & 0xFFFu;
    if ((p & 0x100u) == 0u) {
        if (saturation) bits = saturate_value(bits, p & 3u);
        reg[scalar_index(field)] = bits;
    }
    eat_prefixes(ctrl);
}

void read_matrix(const std::uint32_t *reg, std::uint32_t field, std::uint32_t side,
                 std::uint32_t out[16]) noexcept {
    const std::uint32_t mtx = (field >> 2u) & 7u;
    const std::uint32_t col = field & 3u;
    bool transpose = ((field >> 5u) & 1u) != 0u;
    std::uint32_t row = 0u;
    if (side == 1u) { transpose = false; row = (field >> 5u) & 3u; }
    else if (side == 3u) row = (field >> 6u) & 1u;
    else row = (field >> 5u) & 2u;
    const std::uint32_t base = mtx * 16u;
    for (std::uint32_t j = 0u; j < side; ++j) {
        for (std::uint32_t i = 0u; i < side; ++i) {
            std::uint32_t idx;
            if (transpose) idx = base + (((row + i) & 3u) * 4u) + ((col + j) & 3u);
            else idx = base + (((col + j) & 3u) * 4u) + ((row + i) & 3u);
            out[j * 4u + i] = reg[idx];
        }
    }
}

void write_matrix(std::uint32_t *reg, std::uint32_t field, std::uint32_t side,
                  const std::uint32_t in[16]) noexcept {
    const std::uint32_t mtx = (field >> 2u) & 7u;
    const std::uint32_t col = field & 3u;
    bool transpose = ((field >> 5u) & 1u) != 0u;
    std::uint32_t row = 0u;
    if (side == 1u) { transpose = false; row = (field >> 5u) & 3u; }
    else if (side == 3u) row = (field >> 6u) & 1u;
    else row = (field >> 5u) & 2u;
    const std::uint32_t base = mtx * 16u;
    for (std::uint32_t j = 0u; j < side; ++j) {
        for (std::uint32_t i = 0u; i < side; ++i) {
            std::uint32_t idx;
            if (transpose) idx = base + (((row + i) & 3u) * 4u) + ((col + j) & 3u);
            else idx = base + (((col + j) & 3u) * 4u) + ((row + i) & 3u);
            reg[idx] = in[j * 4u + i];
        }
    }
}

} // namespace
namespace {

struct DotTerm {
    bool active = false;
    int exp = 0;
    std::uint32_t sig = 0;
    bool neg = false;
};

std::uint32_t dot_product(const std::uint32_t s[4], const std::uint32_t t[4]) noexcept {
    DotTerm terms[4];
    bool any_inf = false;
    int inf_sign = 0;
    bool saw_nan = false;
    for (int i = 0; i < 4; ++i) {
        const std::uint32_t x = s[i];
        const std::uint32_t y = t[i];
        const std::uint32_t xa = x & 0x7FFFFFFFu;
        const std::uint32_t ya = y & 0x7FFFFFFFu;
        const std::uint32_t ex = (x >> 23u) & 0xFFu;
        const std::uint32_t ey = (y >> 23u) & 0xFFu;
        const bool x_nan = ex == 255u && (xa & kMantMask) != 0u;
        const bool y_nan = ey == 255u && (ya & kMantMask) != 0u;
        const bool x_inf = ex == 255u && (xa & kMantMask) == 0u;
        const bool y_inf = ey == 255u && (ya & kMantMask) == 0u;
        if (x_nan || y_nan) {
            saw_nan = true;
            continue;
        }
        if (x_inf || y_inf) {
            const bool other_zero = x_inf ? is_zero_or_subnormal(y) : is_zero_or_subnormal(x);
            if (other_zero) {
                saw_nan = true;
                continue;
            }
            const int sign = static_cast<int>(((x ^ y) >> 31u) & 1u);
            if (any_inf && sign != inf_sign) saw_nan = true;
            any_inf = true;
            inf_sign = sign;
            continue;
        }
        if (ex == 0u || ey == 0u) continue;
        const std::uint64_t mx = 0x00800000ull | static_cast<std::uint64_t>(x & kMantMask);
        const std::uint64_t my = 0x00800000ull | static_cast<std::uint64_t>(y & kMantMask);
        const std::uint64_t prod = mx * my;
        std::uint32_t sig = static_cast<std::uint32_t>(prod >> 21u);
        if ((prod & ((1ull << 21u) - 1ull)) != 0ull) sig |= 1u;
        terms[i].active = true;
        terms[i].exp = static_cast<int>(ex) + static_cast<int>(ey) - 254;
        terms[i].sig = sig;
        terms[i].neg = (((x ^ y) >> 31u) & 1u) != 0u;
    }
    if (saw_nan) return kDefaultNan;
    if (any_inf) return (inf_sign ? kSign : 0u) | 0x7F800000u;

    int ehi = -1000000;
    for (const DotTerm &term : terms) {
        if (term.active && term.exp > ehi) ehi = term.exp;
    }
    if (ehi < -100000) return 0u;

    std::int64_t sum = 0;
    for (const DotTerm &term : terms) {
        if (!term.active) continue;
        const int shift = ehi - term.exp;
        std::uint64_t mag = 0u;
        if (shift < 32) mag = static_cast<std::uint64_t>(term.sig) >> shift;
        if (term.neg) sum -= static_cast<std::int64_t>(mag);
        else sum += static_cast<std::int64_t>(mag);
    }
    if (sum == 0) return 0u;
    const bool neg = sum < 0;
    const std::uint64_t mag = neg ? static_cast<std::uint64_t>(-sum)
                                  : static_cast<std::uint64_t>(sum);
    const std::uint64_t q = mag >> 2u;
    if (q == 0ull) return neg ? kSign : 0u;
    int p = 0;
    for (std::uint64_t v = q; v >>= 1u;) ++p;
    std::uint64_t m;
    if (p > 23) {
        const int shift = p - 23;
        std::uint64_t mant = q >> shift;
        const std::uint64_t rem = q & ((1ull << shift) - 1ull);
        const std::uint64_t half = 1ull << (shift - 1);
        if (rem > half || (rem == half && (mant & 1ull) != 0ull)) {
            ++mant;
            if (mant >= (1ull << 24)) {
                mant >>= 1u;
                ++p;
            }
        }
        m = mant;
    } else {
        m = q << static_cast<unsigned>(23 - p);
    }
    int exp_field = ehi + p - 23 + 127;
    if (m == 0ull) return neg ? kSign : 0u;
    if (exp_field <= 0) return neg ? kSign : 0u;
    if (exp_field >= 255) return (neg ? kSign : 0u) | 0x7F800000u;
    return (neg ? kSign : 0u) | (static_cast<std::uint32_t>(exp_field) << 23u) |
           (static_cast<std::uint32_t>(m) & kMantMask);
}

inline double round_nearest_even(double v) noexcept {
    const double fl = std::floor(v);
    const double frac = v - fl;
    if (frac < 0.5) return fl;
    if (frac > 0.5) return fl + 1.0;
    return (std::fmod(fl, 2.0) == 0.0) ? fl : fl + 1.0;
}

std::uint32_t float_to_int_lane(std::uint32_t src, std::uint32_t scale,
                                std::uint32_t mode) noexcept {
    const float f = f_from_bits(src);
    if (std::isnan(f)) return 0x7FFFFFFFu;
    double v = static_cast<double>(f);
    if (scale != 0u) v *= std::ldexp(1.0, static_cast<int>(scale));
    if (!std::isfinite(v)) return v > 0.0 ? 0x7FFFFFFFu : 0x80000000u;
    double r;
    if (mode == 0u) r = round_nearest_even(v);
    else if (mode == 1u) r = std::trunc(v);
    else if (mode == 2u) r = std::ceil(v);
    else r = std::floor(v);
    if (r > static_cast<double>(std::numeric_limits<std::int32_t>::max())) return 0x7FFFFFFFu;
    if (r <= static_cast<double>(std::numeric_limits<std::int32_t>::min())) return 0x80000000u;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(r));
}

std::uint32_t int_to_float_lane(std::uint32_t src, std::uint32_t scale) noexcept {
    float f = static_cast<float>(static_cast<std::int32_t>(src));
    if (scale != 0u) f = std::ldexp(f, -static_cast<int>(scale));
    return bits_from_f(f);
}

std::uint32_t half_to_float(std::uint16_t h) noexcept {
    const std::uint32_t sign = static_cast<std::uint32_t>(h & 0x8000u) << 16u;
    const std::uint32_t exp = (h >> 10u) & 31u;
    const std::uint32_t mant = h & 0x3FFu;
    if (exp == 0u) return sign;
    if (exp == 31u) return sign | 0x7F800000u | mant;
    return sign | ((exp + 112u) << 23u) | (mant << 13u);
}

std::uint16_t float_to_half(std::uint32_t f) noexcept {
    const std::uint32_t sign = (f >> 16u) & 0x8000u;
    const std::uint32_t exp = (f >> 23u) & 0xFFu;
    const std::uint32_t mant = f & 0x7FFFFFu;
    if (exp == 255u) return static_cast<std::uint16_t>(sign | 0x7C00u | (mant & 0x3FFu));
    if (exp < 113u) return static_cast<std::uint16_t>(sign);
    if (exp >= 143u) return static_cast<std::uint16_t>(sign | 0x7C00u);
    return static_cast<std::uint16_t>(sign | ((exp - 112u) << 10u) | (mant >> 13u));
}

std::uint32_t minmax_key(std::uint32_t bits) noexcept {
    const std::uint32_t b = is_zero_or_subnormal(bits) ? 0u : bits;
    const bool neg = (b & kSign) != 0u;
    const std::uint32_t mag = b & 0x7FFFFFFFu;
    return (neg ? 0u : 0x80000000u) | (neg ? ~mag : mag);
}

std::uint32_t minmax_pick(std::uint32_t a, std::uint32_t b, bool is_max) noexcept {
    const std::uint32_t ka = minmax_key(a);
    const std::uint32_t kb = minmax_key(b);
    const bool take_a = is_max ? (ka > kb) : (ka < kb);
    return take_a ? a : b;
}

// The VFPU special functions are all one 128-segment quadratic interpolator:
// the top 7 bits select a segment, x2 is the low 16 bits, and the squared
// offset only sees the top 10 bits of x2.
std::int32_t vfpu_square(std::uint32_t x2) noexcept {
    const std::int32_t t = static_cast<std::int32_t>(x2 >> 6u) - 512;
    const std::int32_t at = t < 0 ? -t : t;
    return (at * at + 255) >> 8;
}

std::int64_t vfpu_interp(const VfpuSeg &seg, std::uint32_t x2) noexcept {
    const std::int64_t linear = (static_cast<std::int64_t>(seg.m) * x2) >> 17;
    const std::int64_t quad =
        (static_cast<std::int64_t>(seg.n) * vfpu_square(x2)) >> 9;
    return static_cast<std::int64_t>(seg.c0) + linear + quad;
}

std::uint32_t vfpu_interp_bits(const VfpuSeg *segments, std::uint32_t index) noexcept {
    const VfpuSeg &seg = segments[index >> 16u];
    return ((static_cast<std::uint32_t>(seg.e - 1) << 23u) +
            static_cast<std::uint32_t>(vfpu_interp(seg, index & 0xFFFFu))) & ~3u;
}

std::uint32_t vfpu_fixed_to_bits(std::uint64_t v, int frac_bits, bool negative) noexcept {
    const std::uint32_t sign = negative ? 0x80000000u : 0u;
    if (v == 0u) return sign;
    const int top = static_cast<int>(std::bit_width(v)) - 1;
    const std::uint64_t sig = top <= 23 ? (v << (23 - top)) : (v >> (top - 23));
    return sign + (static_cast<std::uint32_t>(top - frac_bits + 127) << 23u) +
           (static_cast<std::uint32_t>(sig) & 0x007FFFFFu);
}

std::uint32_t vsqrt_lane(std::uint32_t a) noexcept {
    const std::uint32_t abs_a = a & 0x7FFFFFFFu;
    const std::uint32_t exp = (abs_a >> 23u) & 0xFFu;
    if (exp == 0u) return 0u;
    if (exp == 255u) {
        if ((abs_a & kMantMask) != 0u) return kDefaultNan;
        return (a & kSign) ? kDefaultNan : 0x7F800000u;
    }
    if ((a & kSign) != 0u) return kDefaultNan;
    const std::uint32_t w = (abs_a + 0x00800000u) >> 1u;
    const std::uint32_t seg_index = (w >> 16u) & 0x7Fu;
    const VfpuSeg &seg = kVfpuSqrt[seg_index];
    const std::uint32_t exp_part =
        (static_cast<std::uint32_t>(seg.e - 1 - 64) << 23u) + (w & 0x7F800000u);
    return (exp_part + static_cast<std::uint32_t>(vfpu_interp(seg, w & 0xFFFFu))) & ~3u;
}

std::uint32_t vrcp_lane(std::uint32_t a) noexcept {
    const std::uint32_t abs_a = a & 0x7FFFFFFFu;
    const std::uint32_t exp = (abs_a >> 23u) & 0xFFu;
    if (exp == 0u) return (a & kSign) | 0x7F800000u;
    if (exp == 255u) {
        if ((abs_a & kMantMask) != 0u) return nan_with_sign(a & kSign);
        return a & kSign;
    }
    // Reciprocal results below the smallest normal are flushed to signed zero
    // by the hardware (measured on the exponent/mantissa grid).
    if (exp >= 254u) return a & kSign;
    const std::uint32_t mant = abs_a & kMantMask;
    const VfpuSeg &seg = kVfpuRcp[mant >> 16u];
    const std::uint32_t exp_part =
        static_cast<std::uint32_t>(seg.e - 1 + 127 - static_cast<int>(exp)) << 23u;
    const std::uint32_t out =
        (exp_part + static_cast<std::uint32_t>(vfpu_interp(seg, mant & 0xFFFFu))) & ~3u;
    if ((out & kExpMask) == 0u) return a & kSign;
    return (a & kSign) | out;
}

std::uint32_t vrsq_lane(std::uint32_t a) noexcept {
    const std::uint32_t abs_a = a & 0x7FFFFFFFu;
    const std::uint32_t exp = (abs_a >> 23u) & 0xFFu;
    if (exp == 0u) return (a & kSign) | 0x7F800000u;
    if (exp == 255u) {
        if ((abs_a & kMantMask) != 0u) return nan_with_sign(a & kSign);
        return (a & kSign) ? 0xFF800001u : 0u;
    }
    if ((a & kSign) != 0u) return 0xFF800001u;
    const std::uint32_t w = (abs_a + 0x00800000u) >> 1u;
    const std::uint32_t seg_index = (w >> 16u) & 0x7Fu;
    const VfpuSeg &seg = kVfpuRsq[seg_index];
    const std::uint32_t exp_part =
        (static_cast<std::uint32_t>(seg.e - 1 + 64) << 23u) - (w & 0x7F800000u);
    return (exp_part + static_cast<std::uint32_t>(vfpu_interp(seg, w & 0xFFFFu))) & ~3u;
}

std::uint32_t vexp2_lane(std::uint32_t a) noexcept {
    const std::uint32_t abs_a = a & 0x7FFFFFFFu;
    const bool negative = (a & kSign) != 0u;
    if ((abs_a >> 23u) == 0u) return (abs_a & kMantMask) == 0u ? 0x3F800000u
                                                                : 0x3F800000u;
    if (abs_a > 0x7F800000u) return kDefaultNan;
    if (negative && abs_a >= 0x42FC0000u) return 0u;
    if (!negative && abs_a >= 0x43000000u) return 0x7F800000u;
    const int exp = static_cast<int>((abs_a >> 23u) & 0xFFu);
    std::uint32_t significand = (abs_a & kMantMask) | 0x00800000u;
    std::int32_t fixed;
    if (exp >= 127) fixed = static_cast<std::int32_t>(significand << (exp - 127));
    else if (exp < 104) fixed = 0;
    else fixed = static_cast<std::int32_t>(significand >> (127 - exp));
    if (negative) fixed = -fixed - 1;
    const std::uint32_t frac = static_cast<std::uint32_t>(fixed) & 0x007FFFFFu;
    const std::uint32_t sig_bits =
        frac == 0u ? 0u : vfpu_interp_bits(kVfpuExp2, frac) - 0x3F800000u;
    return 0x3F800000u + (static_cast<std::uint32_t>(fixed) & 0xFF800000u) + sig_bits;
}

std::uint32_t vlog2_lane(std::uint32_t a) noexcept {
    const std::uint32_t abs_a = a & 0x7FFFFFFFu;
    if (abs_a <= 0x007FFFFFu) return 0xFF800000u;
    if ((a & kSign) != 0u) return kDefaultNan;
    if ((abs_a >> 23u) == 255u)
        return 0x7F800000u + ((abs_a & kMantMask) != 0u ? 1u : 0u);
    const std::int32_t exponent = static_cast<std::int32_t>(abs_a >> 23u) - 127;
    const std::uint32_t index = abs_a & kMantMask;
    int d;
    if (exponent < 0) d = 7;
    else if (exponent < 2) d = 0;
    else d = 31 - std::countl_zero(static_cast<std::uint32_t>(exponent));
    const std::int32_t p = 1 << d;
    const VfpuSeg &seg = kVfpuLog2[index >> 16u];
    const std::uint32_t x2 = index & 0xFFFFu;
    const std::int32_t n = seg.n < 0 ? -((-seg.n) & ~(p - 1)) : (seg.n & ~(p - 1));
    const std::int32_t c0 = (seg.c0 + 2 * (seg.n - n)) & ~(p - 1);
    const std::int32_t square = ((n * vfpu_square(x2)) >> 9) & ~(p - 1);
    const std::int64_t m =
        static_cast<std::int64_t>(seg.m) & ~static_cast<std::int64_t>((4 << d) - 1);
    const std::int64_t step = static_cast<std::int64_t>(4 << d) << 17;
    const std::int64_t y =
        (static_cast<std::int64_t>(c0 + square) << 17) + m * static_cast<std::int64_t>(x2);
    const std::int64_t frac =
        exponent >= 0 ? (y & ~(step - 1)) : -(-y & ~(step - 1));
    const std::int64_t sum = (static_cast<std::int64_t>(exponent) << 41) + frac;
    return vfpu_fixed_to_bits(
        static_cast<std::uint64_t>(sum < 0 ? -sum : sum), 41, exponent < 0);
}

std::uint32_t vfpu_sin_fixed(std::uint32_t arg) noexcept {
    if (arg == 0u) return 0u;
    if (arg == 0x00800000u) return 0x10000000u;
    const std::uint32_t y = 0x00800000u - arg;
    const VfpuSeg &seg = kVfpuSin[y >> 16u];
    const std::uint32_t v =
        static_cast<std::uint32_t>(vfpu_interp(seg, y & 0xFFFFu)) & ~3u;
    return seg.e >= 122 ? (v << (seg.e - 122)) : (v >> (122 - seg.e));
}

bool vfpu_sin_reduce(std::uint32_t bits, std::uint32_t &angle, bool &odd) noexcept {
    const std::uint32_t exponent = (bits >> 23u) & 0xFFu;
    std::uint32_t significand = (bits & kMantMask) | 0x00800000u;
    if (exponent == 0xFFu) return false;
    if (exponent < 0x7Fu) {
        if (exponent < 0x7Fu - 23u) significand = 0u;
        else significand >>= (0x7Fu - exponent);
    } else if (exponent > 0x7Fu) {
        if (exponent - 0x7Fu >= 25u && exponent - 0x7Fu < 32u) significand = 0u;
        else if ((exponent & 0x9Fu) == 0x9Fu) significand = 0u;
        else significand <<= ((exponent - 0x7Fu) & 31u);
    }
    odd = ((significand >> 24u) & 1u) != 0u;
    angle = significand & 0x00FFFFFFu;
    return true;
}

std::uint32_t vfpu_sin_from_reduced(std::uint32_t angle, bool negate) noexcept {
    if (angle > 0x00800000u) angle = 0x01000000u - angle;
    return vfpu_fixed_to_bits(vfpu_sin_fixed(angle), 28, negate);
}

std::uint32_t vfpu_cos_from_reduced(std::uint32_t angle, bool negate) noexcept {
    if (angle >= 0x00800000u) {
        angle = 0x01000000u - angle;
        negate = !negate;
    }
    return vfpu_fixed_to_bits(vfpu_sin_fixed(0x00800000u - angle), 28, negate);
}

} // namespace

void init_state(State &state) noexcept {
    for (auto &r : state.reg) r = 0u;
    for (auto &c : state.ctrl) c = 0u;
    state.ctrl[0] = kIdentityPrefix;
    state.ctrl[1] = kIdentityPrefix;
    state.ctrl[2] = 0u;
    state.ctrl[3] = 0x3Fu;
    state.ctrl[7] = 0x7772CEABu;
    state.ctrl[8] = 0x3F800001u;
    state.ctrl[9] = 0x3F800002u;
    state.ctrl[10] = 0x3F800004u;
    state.ctrl[11] = 0x3F800008u;
    state.ctrl[12] = 0x3F800000u;
    state.ctrl[13] = 0x3F800000u;
    state.ctrl[14] = 0x3F800000u;
    state.ctrl[15] = 0x3F800000u;
}

std::uint32_t vector_lane_index(std::uint32_t field, std::uint32_t length,
                                std::uint32_t lane) noexcept {
    if (length == 1u) return static_cast<std::uint32_t>(scalar_index(field));
    const std::uint32_t mtx = (field >> 2u) & 7u;
    const std::uint32_t col = field & 3u;
    const bool transpose = ((field >> 5u) & 1u) != 0u;
    const std::uint32_t row = length == 3u ? ((field >> 6u) & 1u) : ((field >> 5u) & 2u);
    if (transpose) return mtx * 16u + col + (((row + lane) & 3u) * 4u);
    return mtx * 16u + col * 4u + ((row + lane) & 3u);
}

void read_vector(const std::uint32_t *reg, std::uint32_t field, std::uint32_t length,
                 std::uint32_t out[4]) noexcept {
    out[0] = out[1] = out[2] = out[3] = 0u;
    if (length == 0u || length > 4u) return;
    if (length == 1u) {
        out[0] = reg[scalar_index(field)];
        return;
    }
    const std::uint32_t mtx = (field >> 2u) & 7u;
    const std::uint32_t col = field & 3u;
    const bool transpose = ((field >> 5u) & 1u) != 0u;
    const std::uint32_t row = length == 3u ? ((field >> 6u) & 1u) : ((field >> 5u) & 2u);
    if (transpose) {
        const std::uint32_t base = mtx * 16u + col;
        for (std::uint32_t i = 0u; i < length; ++i)
            out[i] = reg[base + (((row + i) & 3u) * 4u)];
    } else {
        const std::uint32_t base = mtx * 16u + col * 4u;
        for (std::uint32_t i = 0u; i < length; ++i)
            out[i] = reg[base + ((row + i) & 3u)];
    }
}

void write_vector(std::uint32_t *reg, std::uint32_t field, std::uint32_t length,
                  const std::uint32_t in[4]) noexcept {
    if (length == 0u || length > 4u) return;
    if (length == 1u) {
        reg[scalar_index(field)] = in[0];
        return;
    }
    const std::uint32_t mtx = (field >> 2u) & 7u;
    const std::uint32_t col = field & 3u;
    const bool transpose = ((field >> 5u) & 1u) != 0u;
    const std::uint32_t row = length == 3u ? ((field >> 6u) & 1u) : ((field >> 5u) & 2u);
    if (transpose) {
        const std::uint32_t base = mtx * 16u + col;
        for (std::uint32_t i = 0u; i < length; ++i)
            reg[base + (((row + i) & 3u) * 4u)] = in[i];
    } else {
        const std::uint32_t base = mtx * 16u + col * 4u;
        for (std::uint32_t i = 0u; i < length; ++i)
            reg[base + ((row + i) & 3u)] = in[i];
    }
}

void load_scalar(std::uint32_t *reg, std::uint32_t field, std::uint32_t value) noexcept {
    reg[scalar_index(field & 0x7Fu)] = value;
}
std::uint32_t store_scalar(const std::uint32_t *reg, std::uint32_t field) noexcept {
    return reg[scalar_index(field & 0x7Fu)];
}

bool is_vfpu_memory_op(std::uint32_t word) noexcept {
    const std::uint32_t prime = word >> 26u;
    return prime == 0x32u || prime == 0x35u || prime == 0x36u ||
           prime == 0x3Au || prime == 0x3Du || prime == 0x3Eu;
}

bool is_vfpu_register_op(std::uint32_t word) noexcept {
    const std::uint32_t prime = word >> 26u;
    return prime == 0x18u || prime == 0x19u || prime == 0x1Bu ||
           prime == 0x34u || prime == 0x37u || prime == 0x3Cu || prime == 0x3Fu;
}

std::uint32_t vadd_bits(std::uint32_t a, std::uint32_t b) noexcept {
    return add_sub_lane(a, b, false);
}
std::uint32_t vsub_bits(std::uint32_t a, std::uint32_t b) noexcept {
    return add_sub_lane(a, b, true);
}
std::uint32_t vmul_bits(std::uint32_t a, std::uint32_t b) noexcept {
    return mul_div_lane(a, b, false);
}
std::uint32_t vdiv_bits(std::uint32_t a, std::uint32_t b) noexcept {
    return mul_div_lane(a, b, true);
}
std::uint32_t vsqrt_bits(std::uint32_t a) noexcept { return vsqrt_lane(a); }
std::uint32_t vrcp_bits(std::uint32_t a) noexcept { return vrcp_lane(a); }
std::uint32_t vrsq_bits(std::uint32_t a) noexcept { return vrsq_lane(a); }
std::uint32_t vexp2_bits(std::uint32_t a) noexcept { return vexp2_lane(a); }
std::uint32_t vlog2_bits(std::uint32_t a) noexcept { return vlog2_lane(a); }
std::uint32_t vdot_bits(const std::uint32_t s[4], const std::uint32_t t[4]) noexcept {
    return dot_product(s, t);
}
std::uint32_t vsin_bits(std::uint32_t x) noexcept {
    std::uint32_t angle = 0u;
    bool odd = false;
    if (!vfpu_sin_reduce(x, angle, odd))
        return (x & kSign) ^ 0x7F800001u;
    const bool negate = ((x & kSign) != 0u) != odd;
    return vfpu_sin_from_reduced(angle, negate);
}
std::uint32_t vcos_bits(std::uint32_t x) noexcept {
    std::uint32_t angle = 0u;
    bool odd = false;
    if (!vfpu_sin_reduce(x, angle, odd)) return 0x7F800001u;
    return vfpu_cos_from_reduced(angle, odd);
}
void vsincos_bits(std::uint32_t x, std::uint32_t &s, std::uint32_t &c) noexcept {
    std::uint32_t angle = 0u;
    bool odd = false;
    if (!vfpu_sin_reduce(x, angle, odd)) {
        s = (x & kSign) ^ 0x7F800001u;
        c = 0x7F800001u;
        return;
    }
    s = vfpu_sin_from_reduced(angle, ((x & kSign) != 0u) != odd);
    c = vfpu_cos_from_reduced(angle, odd);
}

namespace {

bool exec_arith_18(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    const std::uint32_t vd = word & 0x7Fu;
    const std::uint32_t vs = (word >> 8u) & 0x7Fu;
    const std::uint32_t vt = (word >> 16u) & 0x7Fu;
    const std::uint32_t vc0 = (word >> 7u) & 1u;
    const std::uint32_t vc1 = (word >> 15u) & 1u;
    const std::uint32_t length = (vc0 | (vc1 << 1u)) + 1u;
    const std::uint32_t op = (word >> 23u) & 7u;
    if (op == 0u || op == 1u) {
        std::uint32_t s[4], t[4];
        bool si[4], ti[4];
        read_prefixed(reg, vs, length, ctrl[0], s, si);
        read_prefixed(reg, vt, length, ctrl[1], t, ti);
        std::uint32_t out[4]{};
        for (std::uint32_t lane = 0u; lane < length; ++lane) {
            out[lane] = (op == 0u) ? vadd_bits(s[lane], t[lane])
                                   : vsub_bits(s[lane], t[lane]);
            if (si[lane] || ti[lane]) out[lane] = 0u;
        }
        write_dest_vec(reg, ctrl, vd, length, out);
        return true;
    }
    if (op == 7u) {
        std::uint32_t rs[4], rt[4];
        read_vector(reg, vs, length, rs);
        read_vector(reg, vt, length, rt);
        std::uint32_t out[4]{};
        for (std::uint32_t lane = 0u; lane + 1u < length; ++lane)
            out[lane] = vdiv_bits(rs[lane], rt[lane]);
        const std::uint32_t last = length - 1u;
        const PrefixResult ps = apply_prefix_lane(rs, length, 0u, ctrl[0]);
        const PrefixResult pt = apply_prefix_lane(rt, length, 0u, ctrl[1]);
        out[last] = (ps.invalid || pt.invalid) ? 0u : vdiv_bits(ps.bits, pt.bits);
        const std::uint32_t dp = ctrl[2] & 0x3FFFu;
        for (std::uint32_t lane = 0u; lane < length; ++lane) {
            if (lane == last && (dp & 0x100u) != 0u) continue;
            std::uint32_t bits = out[lane];
            if (lane == last) bits = saturate_value(bits, dp & 3u);
            reg[vector_lane_index(vd, length, lane)] = bits;
        }
        eat_prefixes(ctrl);
        return true;
    }
    return false;
}

bool exec_arith_19(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    const std::uint32_t vd = word & 0x7Fu;
    const std::uint32_t vs = (word >> 8u) & 0x7Fu;
    const std::uint32_t vt = (word >> 16u) & 0x7Fu;
    const std::uint32_t vc0 = (word >> 7u) & 1u;
    const std::uint32_t vc1 = (word >> 15u) & 1u;
    const std::uint32_t length = (vc0 | (vc1 << 1u)) + 1u;
    const std::uint32_t op = (word >> 23u) & 7u;
    if (op == 0u) {
        std::uint32_t s[4], t[4];
        bool si[4], ti[4];
        read_prefixed(reg, vs, length, ctrl[0], s, si);
        read_prefixed(reg, vt, length, ctrl[1], t, ti);
        std::uint32_t out[4]{};
        for (std::uint32_t lane = 0u; lane < length; ++lane) {
            out[lane] = vmul_bits(s[lane], t[lane]);
            if (si[lane] || ti[lane]) out[lane] = 0u;
        }
        write_dest_vec(reg, ctrl, vd, length, out);
        return true;
    }
    if (op == 1u) {
        std::uint32_t s[4], t[4];
        bool si[4], ti[4];
        read_prefixed(reg, vs, length, ctrl[0], s, si);
        read_prefixed(reg, vt, length, ctrl[1], t, ti);
        write_dest_scalar(reg, ctrl, vd, dot_product(s, t));
        return true;
    }
    if (op == 2u) {
        std::uint32_t s[4];
        bool si[4];
        read_prefixed(reg, vs, length, ctrl[0], s, si);
        std::uint32_t raw[4]{};
        raw[0] = reg[scalar_index(vt & 0x7Fu)];
        const std::uint32_t tpfx = ctrl[1] & ~0xFFu;
        std::uint32_t t[4]{};
        bool ti[4]{};
        for (std::uint32_t lane = 0u; lane < length; ++lane) {
            PrefixResult pr = apply_prefix_lane(raw, 1u, lane, tpfx);
            t[lane] = pr.bits;
            ti[lane] = pr.invalid;
        }
        std::uint32_t out[4]{};
        for (std::uint32_t lane = 0u; lane < length; ++lane) {
            out[lane] = vmul_bits(s[lane], t[lane]);
            if (si[lane] || ti[lane]) out[lane] = 0u;
        }
        write_dest_vec(reg, ctrl, vd, length, out);
        return true;
    }
    if (op == 4u) {
        std::uint32_t raw_s[4], raw_t[4];
        read_vector(reg, vs, length, raw_s);
        read_vector(reg, vt, length, raw_t);
        const std::uint32_t last_used = length - 1u;
        const std::uint32_t sp = (ctrl[0] & ~(3u << (2u * last_used))) |
                                 (1u << (2u * last_used)) |
                                 (1u << (12u + last_used));
        std::uint32_t s[4]{}, t[4]{};
        for (std::uint32_t lane = 0u; lane < length; ++lane) {
            PrefixResult pr = apply_prefix_lane(raw_s, length, lane, sp);
            s[lane] = pr.bits;
            PrefixResult pt = apply_prefix_lane(raw_t, length, lane, ctrl[1]);
            t[lane] = pt.bits;
        }
        std::uint32_t result = dot_product(s, t);
        if (is_nan(result)) result = clear_sign(result);
        write_dest_scalar(reg, ctrl, vd, result);
        return true;
    }
    return false;
}

bool vcmp_condition(std::uint32_t cond, std::uint32_t a, std::uint32_t b) noexcept {
    const bool an = is_nan(a);
    const bool bn = is_nan(b);
    const float fa = f_from_bits(daz(a));
    const float fb = f_from_bits(daz(b));
    switch (cond & 15u) {
    case 0u: return false;
    case 1u: return !an && !bn && fa == fb;
    case 2u: return !an && !bn && fa < fb;
    case 3u: return !an && !bn && fa <= fb;
    case 4u: return true;
    case 5u: return an || bn || fa != fb;
    case 6u: return !an && !bn && fa >= fb;
    case 7u: return !an && !bn && fa > fb;
    case 8u: return !an && fa == 0.0f;
    case 9u: return an;
    case 10u: return (daz(a) & 0x7FFFFFFFu) == 0x7F800000u;
    case 11u: return an || ((daz(a) & 0x7FFFFFFFu) == 0x7F800000u);
    case 12u: return an || fa != 0.0f;
    case 13u: return !an;
    case 14u: return (daz(a) & 0x7FFFFFFFu) != 0x7F800000u;
    default: return !an && (daz(a) & 0x7FFFFFFFu) != 0x7F800000u;
    }
}

bool exec_arith_1b(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    const std::uint32_t vd = word & 0x7Fu;
    const std::uint32_t vs = (word >> 8u) & 0x7Fu;
    const std::uint32_t vt = (word >> 16u) & 0x7Fu;
    const std::uint32_t vc0 = (word >> 7u) & 1u;
    const std::uint32_t vc1 = (word >> 15u) & 1u;
    const std::uint32_t length = (vc0 | (vc1 << 1u)) + 1u;
    const std::uint32_t op = (word >> 23u) & 7u;
    if (op == 0u) {
        std::uint32_t s[4], t[4];
        bool si[4], ti[4];
        read_prefixed(reg, vs, length, ctrl[0], s, si);
        read_prefixed(reg, vt, length, ctrl[1], t, ti);
        std::uint32_t lane_bits = 0u;
        bool any = false;
        bool all = true;
        for (std::uint32_t lane = 0u; lane < length; ++lane) {
            const bool res = vcmp_condition(word & 15u, s[lane], t[lane]);
            if (res) lane_bits |= (1u << lane);
            any = any || res;
            all = all && res;
        }
        const std::uint32_t mask = ((1u << length) - 1u) | 0x30u;
        const std::uint32_t update = lane_bits | (static_cast<std::uint32_t>(any) << 4u) |
                                     (static_cast<std::uint32_t>(all) << 5u);
        ctrl[3] = (ctrl[3] & ~mask) | (update & mask);
        eat_prefixes(ctrl);
        return true;
    }
    if (op == 2u || op == 3u) {
        std::uint32_t s[4], t[4];
        bool si[4], ti[4];
        read_prefixed(reg, vs, length, ctrl[0], s, si);
        read_prefixed(reg, vt, length, ctrl[1], t, ti);
        std::uint32_t out[4]{};
        for (std::uint32_t lane = 0u; lane < length; ++lane) {
            if (si[lane] || ti[lane]) out[lane] = 0u;
            else out[lane] = minmax_pick(s[lane], t[lane], op == 3u);
        }
        write_dest_vec(reg, ctrl, vd, length, out);
        return true;
    }
    if (op == 5u) {
        std::uint32_t s[4], t[4];
        bool si[4], ti[4];
        read_prefixed(reg, vs, length, ctrl[0], s, si);
        read_prefixed(reg, vt, length, ctrl[1], t, ti);
        std::uint32_t out[4]{};
        for (std::uint32_t lane = 0u; lane < length; ++lane) {
            if (si[lane] || ti[lane]) { out[lane] = 0u; continue; }
            const float fa = f_from_bits(daz(s[lane]));
            const float fb = f_from_bits(daz(t[lane]));
            const float diff = fa - fb;
            if (is_nan(bits_from_f(diff))) {
                const std::uint32_t ks = minmax_key(s[lane]);
                const std::uint32_t kt = minmax_key(t[lane]);
                out[lane] = ks > kt ? 0x3F800000u : (ks < kt ? 0xBF800000u : 0u);
            } else if (is_subnormal(bits_from_f(diff))) {
                out[lane] = 0u;
            } else if (diff > 0.0f) {
                out[lane] = 0x3F800000u;
            } else if (diff < 0.0f) {
                out[lane] = 0xBF800000u;
            } else {
                out[lane] = 0u;
            }
        }
        write_dest_vec(reg, ctrl, vd, length, out);
        return true;
    }
    if (op == 6u || op == 7u) {
        std::uint32_t s[4], t[4];
        bool si[4], ti[4];
        read_prefixed(reg, vs, length, ctrl[0], s, si);
        read_prefixed(reg, vt, length, ctrl[1], t, ti);
        std::uint32_t out[4]{};
        for (std::uint32_t lane = 0u; lane < length; ++lane) {
            if (si[lane] || ti[lane]) { out[lane] = 0u; continue; }
            const float fa = f_from_bits(daz(s[lane]));
            const float fb = f_from_bits(daz(t[lane]));
            bool res = false;
            if (!is_nan(s[lane]) && !is_nan(t[lane]))
                res = (op == 6u) ? (fa >= fb) : (fa < fb);
            out[lane] = res ? 0x3F800000u : 0u;
        }
        write_dest_vec(reg, ctrl, vd, length, out);
        return true;
    }
    return false;
}

bool exec_34_convert(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    const std::uint32_t vd = word & 0x7Fu;
    const std::uint32_t vs = (word >> 8u) & 0x7Fu;
    const std::uint32_t vt = (word >> 16u) & 0x7Fu;
    const std::uint32_t vc0 = (word >> 7u) & 1u;
    const std::uint32_t vc1 = (word >> 15u) & 1u;
    const std::uint32_t length = (vc0 | (vc1 << 1u)) + 1u;
    const std::uint32_t vop3 = (word >> 23u) & 7u;
    if (vop3 == 4u) {
        const std::uint32_t mode = (word >> 21u) & 3u;
        const std::uint32_t imm = (word >> 16u) & 31u;
        std::uint32_t raw[4], out[4]{};
        bool inv[4];
        read_prefixed(reg, vs, length, ctrl[0], raw, inv);
        for (std::uint32_t lane = 0u; lane < length; ++lane)
            out[lane] = float_to_int_lane(raw[lane], imm, mode);
        write_dest_vec(reg, ctrl, vd, length, out, false);
        return true;
    }
    if (vop3 == 5u) {
        const std::uint32_t cmop = (word >> 19u) & 7u;
        if (cmop == 4u || cmop == 5u) {
            const bool tf = (cmop == 5u);
            const std::uint32_t imm3 = (word >> 16u) & 7u;
            std::uint32_t src[4], dst[4];
            bool si[4], di[4];
            read_prefixed(reg, vs, length, ctrl[0], src, si);
            read_prefixed(reg, vd, length, ctrl[1], dst, di);
            std::uint32_t rawd[4];
            read_vector(reg, vd, length, rawd);
            const std::uint32_t cc = ctrl[3] & 0x3Fu;
            if (imm3 < 6u) {
                const bool bit = ((cc >> imm3) & 1u) != 0u;
                if (bit == !tf)
                    for (std::uint32_t i = 0u; i < length; ++i) dst[i] = src[i];
            } else if (imm3 == 6u) {
                for (std::uint32_t i = 0u; i < length; ++i) {
                    if ((((cc >> i) & 1u) != 0u) == !tf) dst[i] = src[i];
                }
            } else if (tf) {
                for (std::uint32_t i = 0u; i < length; ++i) dst[i] = src[i];
            }
            write_dest_vec(reg, ctrl, vd, length, dst);
            return true;
        }
        const std::uint32_t imm = (word >> 16u) & 31u;
        std::uint32_t raw[4], out[4]{};
        bool inv[4];
        read_prefixed(reg, vs, length, ctrl[0], raw, inv);
        for (std::uint32_t lane = 0u; lane < length; ++lane)
            out[lane] = int_to_float_lane(raw[lane], imm);
        write_dest_vec(reg, ctrl, vd, length, out);
        return true;
    }
    (void)vt;
    return false;
}

bool exec_34_unary_core(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    const std::uint32_t vd = word & 0x7Fu;
    const std::uint32_t vs = (word >> 8u) & 0x7Fu;
    const std::uint32_t sub = (word >> 16u) & 0x7Fu;
    const std::uint32_t vc0 = (word >> 7u) & 1u;
    const std::uint32_t vc1 = (word >> 15u) & 1u;
    const std::uint32_t length = (vc0 | (vc1 << 1u)) + 1u;
    std::uint32_t raw[4], out[4]{};
    bool inv[4];
    if (sub == 0u) {
        read_prefixed(reg, vs, length, ctrl[0], raw, inv);
        write_dest_vec(reg, ctrl, vd, length, raw);
        return true;
    }
    if (sub == 1u || sub == 2u) {
        const std::uint32_t user = ctrl[0];
        const std::uint32_t forced = (sub == 1u)
            ? ((user & ~0x00000F00u) | 0x00000F00u)
            : ((user & ~0x000F0000u) | 0x000F0000u);
        read_prefixed(reg, vs, length, forced, raw, inv);
        write_dest_vec(reg, ctrl, vd, length, raw);
        return true;
    }
    if (sub == 3u) {
        const std::uint32_t mask = length >= 3u ? 3u : 1u;
        const std::uint32_t off = vd & mask;
        const std::uint32_t user = ctrl[0];
        for (std::uint32_t lane = 0u; lane < length; ++lane) {
            out[lane] = (lane == off) ? 0x3F800000u : 0u;
            if (((user >> (16u + lane)) & 1u) != 0u) out[lane] = flip_sign(out[lane]);
        }
        write_dest_vec(reg, ctrl, vd, length, out);
        return true;
    }
    if (sub == 4u || sub == 5u) {
        read_prefixed(reg, vs, length, ctrl[0], raw, inv);
        for (std::uint32_t lane = 0u; lane < length; ++lane)
            out[lane] = saturate_value(raw[lane], sub == 4u ? 1u : 3u);
        write_dest_vec(reg, ctrl, vd, length, out);
        return true;
    }
    if (sub == 6u || sub == 7u) {
        const std::uint32_t user = ctrl[0];
        const std::uint32_t base = (sub == 7u) ? 0x3F800000u : 0u;
        for (std::uint32_t lane = 0u; lane < length; ++lane) {
            out[lane] = base;
            if (((user >> (16u + lane)) & 1u) != 0u) out[lane] = flip_sign(out[lane]);
        }
        write_dest_vec(reg, ctrl, vd, length, out);
        return true;
    }
    return false;
}

std::uint32_t unary_estimate_op(std::uint32_t sub, std::uint32_t x) noexcept {
    switch (sub) {
    case 16u: return vrcp_lane(x);
    case 17u: return vrsq_lane(x);
    case 18u: return vsin_bits(x);
    case 19u: return vcos_bits(x);
    case 20u: return vexp2_lane(x);
    case 21u: return vlog2_lane(x);
    case 22u: return vsqrt_lane(x);
    case 23u: return 0u;
    case 24u: return flip_sign(vrcp_lane(x));
    case 26u: return flip_sign(vsin_bits(x));
    case 28u: return vexp2_lane(x ^ kSign);
    default: return 0u;
    }
}

bool exec_34_estimate(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    const std::uint32_t vd = word & 0x7Fu;
    const std::uint32_t vs = (word >> 8u) & 0x7Fu;
    const std::uint32_t sub = (word >> 16u) & 0x7Fu;
    const std::uint32_t vc0 = (word >> 7u) & 1u;
    const std::uint32_t vc1 = (word >> 15u) & 1u;
    const std::uint32_t length = (vc0 | (vc1 << 1u)) + 1u;
    if (sub < 16u || sub > 28u || sub == 25u || sub == 27u) return false;
    std::uint32_t raw[4]{};
    read_vector(reg, vs, length, raw);
    std::uint32_t out[4]{};
    for (std::uint32_t lane = 0u; lane + 1u < length; ++lane)
        out[lane] = unary_estimate_op(sub, raw[lane]);
    const std::uint32_t last = length - 1u;
    const std::uint32_t pref = ctrl[0];
    const std::uint32_t swz = pref & 3u;
    const bool absb = (pref & 0x100u) != 0u;
    const bool cst = (pref & 0x1000u) != 0u;
    const bool neg = (pref & 0x10000u) != 0u;
    if (cst) {
        std::uint32_t x = kPrefixConst[swz + (absb ? 4u : 0u)];
        if (neg) x = flip_sign(x);
        out[last] = unary_estimate_op(sub, x);
    } else if (swz == 0u) {
        std::uint32_t x = raw[last];
        if (absb) x = clear_sign(x);
        if (neg) x = flip_sign(x);
        out[last] = unary_estimate_op(sub, x);
    } else {
        out[last] = 0u;
    }
    const std::uint32_t dp = ctrl[2] & 0xFFFu;
    for (std::uint32_t lane = 0u; lane < length; ++lane) {
        if (lane == last) {
            if ((dp & 0x100u) != 0u) continue;
            out[lane] = saturate_value(out[lane], dp & 3u);
        }
        reg[vector_lane_index(vd, length, lane)] = out[lane];
    }
    eat_prefixes(ctrl);
    return true;
}

bool exec_34_half(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    const std::uint32_t vd = word & 0x7Fu;
    const std::uint32_t vs = (word >> 8u) & 0x7Fu;
    const std::uint32_t sub = (word >> 16u) & 0x7Fu;
    const std::uint32_t vc0 = (word >> 7u) & 1u;
    const std::uint32_t vc1 = (word >> 15u) & 1u;
    const std::uint32_t length = (vc0 | (vc1 << 1u)) + 1u;
    if (sub != 50u && sub != 51u) return false;
    std::uint32_t raw[4]{};
    bool inv[4];
    read_prefixed(reg, vs, length, ctrl[0], raw, inv);
    std::uint32_t src[4]{};
    for (std::uint32_t i = 0u; i < 4u; ++i) src[i] = raw[i];
    std::uint32_t out[4]{};
    if (sub == 50u) {
        const std::uint32_t w0 = static_cast<std::uint32_t>(float_to_half(src[0])) |
                                 (static_cast<std::uint32_t>(float_to_half(src[1])) << 16u);
        const std::uint32_t w1 = static_cast<std::uint32_t>(float_to_half(src[2])) |
                                 (static_cast<std::uint32_t>(float_to_half(src[3])) << 16u);
        out[0] = w0;
        out[1] = w1;
        const std::uint32_t outlen = (length <= 2u) ? 1u : 2u;
        write_dest_vec(reg, ctrl, vd, outlen, out);
    } else {
        const std::uint32_t w0 = src[0];
        out[0] = half_to_float(static_cast<std::uint16_t>(w0));
        out[1] = half_to_float(static_cast<std::uint16_t>(w0 >> 16u));
        const std::uint32_t w1 = src[1];
        out[2] = half_to_float(static_cast<std::uint16_t>(w1));
        out[3] = half_to_float(static_cast<std::uint16_t>(w1 >> 16u));
        write_dest_vec(reg, ctrl, vd, 4u, out);
    }
    return true;
}

bool exec_34_v2i(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    const std::uint32_t vd = word & 0x7Fu;
    const std::uint32_t vs = (word >> 8u) & 0x7Fu;
    const std::uint32_t sub = (word >> 16u) & 0x7Fu;
    const std::uint32_t vc0 = (word >> 7u) & 1u;
    const std::uint32_t vc1 = (word >> 15u) & 1u;
    const std::uint32_t length = (vc0 | (vc1 << 1u)) + 1u;
    if (sub < 56u || sub > 63u) return false;
    std::uint32_t raw[4]{};
    read_vector(reg, vs, length, raw);
    std::uint32_t out[4]{};
    if (sub == 56u) {
        const std::uint32_t w = raw[0];
        for (std::uint32_t lane = 0u; lane < 4u; ++lane) {
            const std::uint32_t b = (w >> (8u * lane)) & 0xFFu;
            out[lane] = (b * 0x01010101u) >> 1u;
        }
        write_dest_vec(reg, ctrl, vd, 4u, out);
        return true;
    }
    if (sub == 57u) {
        const std::uint32_t w = raw[0];
        out[0] = (w & 0x000000FFu) << 24u;
        out[1] = (w & 0x0000FF00u) << 16u;
        out[2] = (w & 0x00FF0000u) << 8u;
        out[3] = w & 0xFF000000u;
        write_dest_vec(reg, ctrl, vd, 4u, out);
        return true;
    }
    if (sub == 58u || sub == 59u) {
        const std::uint32_t outlen = length == 1u ? 2u : 4u;
        const std::uint32_t count = length < 2u ? length : 2u;
        for (std::uint32_t i = 0u; i < count; ++i) {
            const std::uint32_t w = raw[i];
            if (sub == 58u) {
                out[i * 2u] = (w & 0xFFFFu) << 15u;
                out[i * 2u + 1u] = (w >> 16u) << 15u;
            } else {
                out[i * 2u] = (w & 0xFFFFu) << 16u;
                out[i * 2u + 1u] = w & 0xFFFF0000u;
            }
        }
        write_dest_vec(reg, ctrl, vd, outlen, out);
        return true;
    }
    if (sub == 60u) {
        std::uint32_t packed = 0u;
        for (std::uint32_t lane = 0u; lane < 4u; ++lane) {
            const std::uint32_t v = raw[lane];
            std::uint32_t u = 0u;
            if ((v & 0x80000000u) == 0u) {
                u = v >> 23u;
                if (u > 255u) u = 255u;
            }
            packed |= (u & 0xFFu) << (8u * lane);
        }
        write_dest_scalar(reg, ctrl, vd, packed);
        return true;
    }
    if (sub == 61u) {
        std::uint32_t packed = 0u;
        for (std::uint32_t lane = 0u; lane < 4u; ++lane) {
            const std::uint32_t b = static_cast<std::uint32_t>(
                static_cast<std::int32_t>(raw[lane]) >> 24) & 0xFFu;
            packed |= b << (8u * lane);
        }
        write_dest_scalar(reg, ctrl, vd, packed);
        return true;
    }
    if (sub == 62u) {
        for (std::uint32_t lane = 0u; lane < 4u; ++lane) {
            out[lane] = (raw[lane] & 0x80000000u) ? 0u : ((raw[lane] >> 15u) & 0xFFFFu);
        }
        write_dest_vec(reg, ctrl, vd, 4u, out);
        return true;
    }
    if (sub == 63u) {
        const std::uint32_t outlen = (length + 1u) / 2u;
        std::uint32_t packed[4]{};
        for (std::uint32_t i = 0u; i < outlen; ++i) {
            const std::uint32_t lo = (raw[2u * i] >> 16u) & 0xFFFFu;
            const std::uint32_t hi = (2u * i + 1u < length)
                ? ((raw[2u * i + 1u] >> 16u) & 0xFFFFu) : 0u;
            packed[i] = lo | (hi << 16u);
        }
        write_dest_vec(reg, ctrl, vd, outlen, packed);
        return true;
    }
    return false;
}

bool exec_34_vfad(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    const std::uint32_t vd = word & 0x7Fu;
    const std::uint32_t vs = (word >> 8u) & 0x7Fu;
    const std::uint32_t vc0 = (word >> 7u) & 1u;
    const std::uint32_t vc1 = (word >> 15u) & 1u;
    const std::uint32_t length = (vc0 | (vc1 << 1u)) + 1u;
    std::uint32_t raw[4]{};
    bool inv[4]{};
    read_prefixed(reg, vs, length, ctrl[0], raw, inv);
    std::uint32_t acc = raw[0];
    bool any_invalid = inv[0];
    for (std::uint32_t lane = 1u; lane < length; ++lane) {
        acc = vadd_bits(acc, raw[lane]);
        any_invalid = any_invalid || inv[lane];
    }
    if (any_invalid) acc = 0u;
    write_dest_scalar(reg, ctrl, vd, acc);
    return true;
}

bool exec_prefix_37(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    const std::uint32_t vop3 = (word >> 23u) & 7u;
    const std::uint32_t vt = (word >> 16u) & 0x7Fu;
    if (vop3 == 6u) {
        const std::int32_t imm = static_cast<std::int16_t>(word & 0xFFFFu);
        write_dest_scalar(reg, ctrl, vt, bits_from_f(static_cast<float>(imm)));
        return true;
    }
    if (vop3 == 7u) {
        const std::uint16_t h = static_cast<std::uint16_t>(word & 0xFFFFu);
        write_dest_scalar(reg, ctrl, vt, half_to_float(h));
        return true;
    }
    const std::uint32_t top = word >> 24u;
    if (top == 0xDCu) {
        ctrl[0] = word & 0x000FFFFFu;
        return true;
    }
    if (top == 0xDDu) {
        ctrl[1] = word & 0x000FFFFFu;
        return true;
    }
    if (top == 0xDEu) {
        ctrl[2] = word & 0x00000FFFu;
        return true;
    }
    return false;
}

bool exec_mat_tfm(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    const std::uint32_t vop3 = (word >> 23u) & 7u;
    const std::uint32_t vd = word & 0x7Fu;
    const std::uint32_t vs = (word >> 8u) & 0x7Fu;
    const std::uint32_t vt = (word >> 16u) & 0x7Fu;
    const std::uint32_t vc0 = (word >> 7u) & 1u;
    const std::uint32_t vc1 = (word >> 15u) & 1u;
    const std::uint32_t size_code = vc0 | (vc1 << 1u);
    if (vop3 == 0u) {
        const std::uint32_t side = size_code + 1u;
        std::uint32_t s[16]{}, t[16]{};
        read_matrix(reg, vs, side, s);
        read_matrix(reg, vt, side, t);
        std::uint32_t d[16]{};
        for (std::uint32_t a = 0u; a < side; ++a) {
            for (std::uint32_t b = 0u; b < side; ++b) {
                std::uint32_t sv[4]{}, tv[4]{};
                for (std::uint32_t k = 0u; k < side; ++k) {
                    sv[k] = s[b * 4u + k];
                    tv[k] = t[a * 4u + k];
                }
                d[a * 4u + b] = dot_product(sv, tv);
            }
        }
        write_matrix(reg, vd, side, d);
        eat_prefixes(ctrl);
        return true;
    }
    if (vop3 >= 1u && vop3 <= 3u) {
        const std::uint32_t side = vop3 + 1u;
        const std::uint32_t src_len = size_code + 1u;
        const bool vhtfm = (src_len + 1u == side);
        if (src_len != side && !vhtfm) return false;
        std::uint32_t m[16]{};
        read_matrix(reg, vs, side, m);
        std::uint32_t t[4]{};
        read_vector(reg, vt, src_len, t);
        if (vhtfm) t[side - 1u] = 0x3F800000u;
        std::uint32_t out[4]{};
        for (std::uint32_t row = 0u; row < side; ++row) {
            std::uint32_t mrow[4]{};
            for (std::uint32_t k = 0u; k < side; ++k) mrow[k] = m[row * 4u + k];
            for (std::uint32_t k = 0u; k < 4u; ++k) {
                if (k >= side) { mrow[k] = 0u; t[k] = 0u; }
            }
            out[row] = dot_product(mrow, t);
        }
        write_vector(reg, vd, side, out);
        eat_prefixes(ctrl);
        return true;
    }
    return false;
}

bool exec_mat_mscl(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    const std::uint32_t vop3 = (word >> 23u) & 7u;
    if (vop3 != 4u) return false;
    const std::uint32_t vd = word & 0x7Fu;
    const std::uint32_t vs = (word >> 8u) & 0x7Fu;
    const std::uint32_t vt = (word >> 16u) & 0x7Fu;
    const std::uint32_t vc0 = (word >> 7u) & 1u;
    const std::uint32_t vc1 = (word >> 15u) & 1u;
    const std::uint32_t side = (vc0 | (vc1 << 1u)) + 1u;
    std::uint32_t s[16]{}, old[16]{}, d[16]{};
    read_matrix(reg, vs, side, s);
    read_matrix(reg, vd, side, old);
    const std::uint32_t scalar = reg[scalar_index(vt & 0x7Fu)];
    const std::uint32_t last = side - 1u;
    for (std::uint32_t row = 0u; row < last; ++row)
        for (std::uint32_t col = 0u; col < side; ++col)
            d[row * 4u + col] = vmul_bits(s[row * 4u + col], scalar);
    std::uint32_t rawrow[4]{};
    for (std::uint32_t col = 0u; col < side; ++col)
        rawrow[col] = s[last * 4u + col];
    std::uint32_t traw[4]{};
    const std::uint32_t slane = (vt >> 5u) & 3u;
    traw[slane] = scalar;
    const std::uint32_t tpfx = (ctrl[1] & ~0xFFu) | (slane * 0x55u);
    for (std::uint32_t col = 0u; col < side; ++col) {
        const PrefixResult ps = apply_prefix_lane(rawrow, side, col, ctrl[0]);
        const PrefixResult pt = apply_prefix_lane(traw, 4u, col, tpfx);
        d[last * 4u + col] = vmul_bits(ps.bits, pt.bits);
    }
    const std::uint32_t dp = ctrl[2];
    for (std::uint32_t col = 0u; col < side; ++col) {
        if (((dp >> (8u + col)) & 1u) != 0u)
            d[last * 4u + col] = old[last * 4u + col];
        else
            d[last * 4u + col] = saturate_value(d[last * 4u + col], (dp >> (2u * col)) & 3u);
    }
    write_matrix(reg, vd, side, d);
    eat_prefixes(ctrl);
    return true;
}

bool exec_mat_init(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    const std::uint32_t vop3 = (word >> 23u) & 7u;
    if (vop3 != 7u) return false;
    if (((word >> 21u) & 3u) != 0u) return false;
    const std::uint32_t op = (word >> 16u) & 15u;
    const std::uint32_t vd = word & 0x7Fu;
    const std::uint32_t vs = (word >> 8u) & 0x7Fu;
    const std::uint32_t vc0 = (word >> 7u) & 1u;
    const std::uint32_t vc1 = (word >> 15u) & 1u;
    const std::uint32_t side = (vc0 | (vc1 << 1u)) + 1u;
    std::uint32_t d[16]{};
    if (op == 0u) {
        read_matrix(reg, vs, side, d);
    } else if (op == 3u || op == 6u || op == 7u) {
        for (std::uint32_t row = 0u; row < side; ++row)
            for (std::uint32_t col = 0u; col < side; ++col) {
                if (op == 7u) d[row * 4u + col] = 0x3F800000u;
                else if (op == 3u && row == col) d[row * 4u + col] = 0x3F800000u;
                else d[row * 4u + col] = 0u;
            }
    } else {
        return false;
    }
    write_matrix(reg, vd, side, d);
    eat_prefixes(ctrl);
    return true;
}

bool exec_vrot(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    if (((word >> 23u) & 7u) != 7u) return false;
    if (((word >> 21u) & 3u) != 1u) return false;
    const std::uint32_t vd = word & 0x7Fu;
    const std::uint32_t vs = (word >> 8u) & 0x7Fu;
    const std::uint32_t imm = (word >> 16u) & 31u;
    const std::uint32_t vc0 = (word >> 7u) & 1u;
    const std::uint32_t vc1 = (word >> 15u) & 1u;
    const std::uint32_t length = (vc0 | (vc1 << 1u)) + 1u;
    const std::uint32_t raw = reg[scalar_index(vs)];
    std::uint32_t sin_bits = 0u;
    std::uint32_t cos_bits = 0x3F800000u;
    if ((ctrl[0] & 0xFFFFFu) == kIdentityPrefix) {
        vsincos_bits(raw, sin_bits, cos_bits);
    } else {
        std::uint32_t rawv[4]{ raw, 0u, 0u, 0u };
        const std::uint32_t sp = ctrl[0] & ~0x10000u;
        const PrefixResult pv = apply_prefix_lane(rawv, 1u, 0u, sp);
        if (pv.invalid) sin_bits = 0u;
        else {
            std::uint32_t dummy_cos = 0u;
            vsincos_bits(pv.bits, sin_bits, dummy_cos);
        }
        std::uint32_t dummy_sin = 0u;
        vsincos_bits(raw, dummy_sin, cos_bits);
    }
    if ((imm & 16u) != 0u) sin_bits = flip_sign(sin_bits);
    const std::uint32_t cl = imm & 3u;
    const std::uint32_t sl = (imm >> 2u) & 3u;
    std::uint32_t out[4]{};
    for (std::uint32_t e = 0u; e < length; ++e) {
        if (cl == sl) out[e] = (e == cl) ? cos_bits : sin_bits;
        else if (e == cl) out[e] = cos_bits;
        else if (e == sl) out[e] = sin_bits;
        else out[e] = 0u;
    }
    const std::uint32_t dp = ctrl[2] & 0xFFFu;
    for (std::uint32_t lane = 0u; lane < length; ++lane) {
        std::uint32_t bits = out[lane];
        if (lane != cl) {
            if (((dp >> (8u + lane)) & 1u) != 0u) continue;
            bits = saturate_value(bits, (dp >> (2u * lane)) & 3u);
        }
        reg[vector_lane_index(vd, length, lane)] = bits;
    }
    eat_prefixes(ctrl);
    return true;
}

} // namespace

bool execute_register(std::uint32_t *reg, std::uint32_t *ctrl, std::uint32_t word) noexcept {
    if (!is_vfpu_register_op(word)) return false;
    const std::uint32_t prime = word >> 26u;
    switch (prime) {
    case 0x18u:
        return exec_arith_18(reg, ctrl, word);
    case 0x19u:
        return exec_arith_19(reg, ctrl, word);
    case 0x1Bu:
        return exec_arith_1b(reg, ctrl, word);
    case 0x34u: {
        const std::uint32_t vop3 = (word >> 23u) & 7u;
        if (vop3 == 4u || vop3 == 5u) return exec_34_convert(reg, ctrl, word);
        if (vop3 == 0u) {
            const std::uint32_t sub = (word >> 16u) & 0x7Fu;
            if (((word >> 21u) & 3u) == 3u) {
                const std::uint32_t selector = (word >> 16u) & 31u;
                const std::uint32_t length = (((word >> 7u) & 1u) |
                    (((word >> 15u) & 1u) << 1u)) + 1u;
                std::uint32_t own[4]{};
                const std::uint32_t v = kConstTable[selector & 31u];
                for (auto &x : own) x = v;
                write_dest_vec(reg, ctrl, word & 0x7Fu, length, own);
                return true;
            }
            if (exec_34_unary_core(reg, ctrl, word)) return true;
            if (sub >= 16u && sub <= 28u) return exec_34_estimate(reg, ctrl, word);
            if (sub == 50u || sub == 51u) return exec_34_half(reg, ctrl, word);
            if (sub >= 56u && sub <= 63u) return exec_34_v2i(reg, ctrl, word);
            if (sub == 70u) return exec_34_vfad(reg, ctrl, word);
            return false;
        }
        return false;
    }
    case 0x37u:
        return exec_prefix_37(reg, ctrl, word);
    case 0x3Cu: {
        const std::uint32_t vop3 = (word >> 23u) & 7u;
        if (vop3 <= 3u) return exec_mat_tfm(reg, ctrl, word);
        if (vop3 == 4u) return exec_mat_mscl(reg, ctrl, word);
        if (vop3 == 7u) {
            const std::uint32_t vtop2 = (word >> 21u) & 3u;
            if (vtop2 == 1u) return exec_vrot(reg, ctrl, word);
            if (vtop2 == 0u) return exec_mat_init(reg, ctrl, word);
        }
        return false;
    }
    case 0x3Fu:
        if ((word & 0xFFFF0000u) != 0xFFFF0000u) eat_prefixes(ctrl);
        return true;
    default:
        return false;
    }
}

bool execute_register(State &state, std::uint32_t word) noexcept {
    return execute_register(state.reg, state.ctrl, word);
}

} // namespace gt_vfpu

// The operations of the VFPU that scalar FPU code cannot reproduce bit for bit, for rewrite/include/gt_fpu.h.
extern "C" {
std::uint32_t gt_vfpu_c_dot(const std::uint32_t *s, const std::uint32_t *t) { return gt_vfpu::vdot_bits(s, t); }
void gt_vfpu_c_sincos(std::uint32_t x, std::uint32_t *s, std::uint32_t *c) { gt_vfpu::vsincos_bits(x, *s, *c); }
std::uint32_t gt_vfpu_c_exp2(std::uint32_t x) { return gt_vfpu::vexp2_bits(x); }
std::uint32_t gt_vfpu_c_rcp(std::uint32_t x) { return gt_vfpu::vrcp_bits(x); }
std::uint32_t gt_vfpu_c_rsq(std::uint32_t x) { return gt_vfpu::vrsq_bits(x); }
std::uint32_t gt_vfpu_c_sqrt(std::uint32_t x) { return gt_vfpu::vsqrt_bits(x); }
}
