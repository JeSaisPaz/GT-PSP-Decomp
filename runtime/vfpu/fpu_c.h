/* Exact Allegrex scalar FPU semantics, hardware-verified against PSP probes.
 * C-compatible (gnu89/C++): usable by readable rewrites through gt_fpu.h and
 * by runtime/vfpu/fpu_ops.hpp.  All operations are bit-exact.  On x86-64 the
 * common case (nearest rounding, normal operands and result) uses the SSE
 * unit, which gives the same bits; everything else, and every other target,
 * uses the integer implementation.
 */
#ifndef GT_VFPU_FPU_C_H
#define GT_VFPU_FPU_C_H

#include <stdint.h>

#define GT_FPU_DEFAULT_NAN 0x7FC00000u
#define GT_FPU_SIGN 0x80000000u
#define GT_FPU_QUIET_BIT 0x00400000u
#define GT_FPU_FS_BIT 0x01000000u
#define GT_FPU_INF 0x7F800000u

#define GT_FPU_EX_INEXACT 1u
#define GT_FPU_EX_UNDERFLOW 2u
#define GT_FPU_EX_OVERFLOW 4u
#define GT_FPU_EX_DIVZERO 8u
#define GT_FPU_EX_INVALID 16u

#if defined(__GNUC__)
#define GT_FPU_INLINE static __inline__ __attribute__((unused))
#else
#define GT_FPU_INLINE static inline
#endif

GT_FPU_INLINE int gt_fpu_bit_width64(uint64_t v)
{
    int n = 0;
    while (v != 0u) {
        v >>= 1u;
        ++n;
    }
    return n;
}

GT_FPU_INLINE uint32_t gt_fpu_fcsr_with_exceptions(uint32_t fcr31, uint32_t ex)
{
    ex &= 0x1Fu;
    return fcr31 | (ex << 2u) | (ex << 12u);
}

GT_FPU_INLINE uint32_t gt_fpu_finish(uint32_t result, uint32_t fcr31,
                                    uint32_t ex, uint32_t *next_fcr)
{
    /* In flush-to-zero mode the tiny result is zero; hardware keeps the
     * underflow flag but does not also report inexact for the flush. */
    if ((fcr31 & GT_FPU_FS_BIT) != 0u && (ex & GT_FPU_EX_UNDERFLOW) != 0u)
        ex &= ~GT_FPU_EX_INEXACT;
    if (next_fcr != 0)
        *next_fcr = gt_fpu_fcsr_with_exceptions(fcr31, ex);
    return result;
}

GT_FPU_INLINE int gt_fpu_is_nan(uint32_t bits)
{
    return (bits & 0x7FFFFFFFu) > GT_FPU_INF;
}

GT_FPU_INLINE int gt_fpu_is_snan(uint32_t bits)
{
    return gt_fpu_is_nan(bits) && (bits & GT_FPU_QUIET_BIT) == 0u;
}

GT_FPU_INLINE int gt_fpu_is_inf(uint32_t bits)
{
    return (bits & 0x7FFFFFFFu) == GT_FPU_INF;
}

GT_FPU_INLINE int gt_fpu_is_zero(uint32_t bits)
{
    return (bits & 0x7FFFFFFFu) == 0u;
}

GT_FPU_INLINE uint32_t gt_fpu_quiet(uint32_t bits)
{
    return bits | GT_FPU_QUIET_BIT;
}

GT_FPU_INLINE uint32_t gt_fpu_binary_nan(uint32_t a, uint32_t b)
{
    const int an = gt_fpu_is_nan(a);
    const int bn = gt_fpu_is_nan(b);
    if (an && bn) {
        if (!gt_fpu_is_snan(a) && gt_fpu_is_snan(b))
            return gt_fpu_quiet(b);
        return gt_fpu_quiet(a);
    }
    if (an)
        return gt_fpu_quiet(a);
    return gt_fpu_quiet(b);
}

GT_FPU_INLINE int gt_fpu_any_nan(uint32_t a, uint32_t b)
{
    return gt_fpu_is_nan(a) || gt_fpu_is_nan(b);
}

GT_FPU_INLINE uint32_t gt_fpu_flush_result(uint32_t result, uint32_t fcr31)
{
    if ((fcr31 & GT_FPU_FS_BIT) != 0u && (result & 0x7F800000u) == 0u &&
        (result & 0x007FFFFFu) != 0u)
        return result & GT_FPU_SIGN;
    return result;
}

GT_FPU_INLINE uint32_t gt_fpu_round_mode(uint32_t fcr31)
{
    return fcr31 & 3u;
}

GT_FPU_INLINE uint64_t gt_fpu_sqrt_u64(uint64_t n)
{
    uint64_t res = 0u;
    uint64_t bit = 1ull << 62u;
    while (bit > n)
        bit >>= 2u;
    while (bit != 0u) {
        if (n >= res + bit) {
            n -= res + bit;
            res = (res >> 1u) + bit;
        } else {
            res >>= 1u;
        }
        bit >>= 2u;
    }
    return res;
}

/* Host fast paths; GT_FPU_SOFT_ONLY leaves them out (fpu_ops_test compares). */
#if defined(__x86_64__) && defined(__GNUC__) && !defined(GT_FPU_SOFT_ONLY)
#define GT_FPU_HOST 1

typedef union { uint32_t u; float f; } gt_fpu_host_bits;

GT_FPU_INLINE int gt_fpu_is_normal(uint32_t bits)
{
    return ((bits >> 23u) & 0xFFu) - 1u < 254u;
}

/* Two normal operands and nearest rounding: the host may do the operation. */
GT_FPU_INLINE int gt_fpu_host_ok(uint32_t a, uint32_t b, uint32_t fcr31)
{
    return (fcr31 & 3u) == 0u && gt_fpu_is_normal(a) && gt_fpu_is_normal(b);
}

/* A normal result raises at most inexact. */
GT_FPU_INLINE uint32_t gt_fpu_host_finish(uint32_t result, int exact, uint32_t fcr31,
                                          uint32_t *next_fcr)
{
    if (next_fcr != 0)
        *next_fcr = gt_fpu_fcsr_with_exceptions(fcr31, exact ? 0u : GT_FPU_EX_INEXACT);
    return result;
}
#endif

/* Round (num / den) * 2^exp2 to a float with the selected rounding mode.
 * mode: 0 nearest-even, 1 toward zero, 2 toward +inf, 3 toward -inf. */
GT_FPU_INLINE uint32_t gt_fpu_round_ratio(int neg, uint64_t num, uint64_t den,
                                          int exp2, uint32_t mode,
                                          uint32_t *ex)
{
    uint32_t exv = 0u;
    const uint32_t sign = neg ? GT_FPU_SIGN : 0u;
    const int lnum = gt_fpu_bit_width64(num);
    const int lden = gt_fpu_bit_width64(den);
    const int k = lnum - lden;
    int floor_log;
    int unbiased;
    int shift;
    uint64_t q;
    uint64_t rem;
    uint64_t d;
    int up;
    if (k >= 0)
        floor_log = (num >= (den << k)) ? k : k - 1;
    else
        floor_log = ((num << (-k)) >= den) ? k : k - 1;
    unbiased = exp2 + floor_log;
    shift = 23 - floor_log;
    if (unbiased >= -126) {
        if (shift >= 0) {
            q = (num << shift) / den;
            rem = (num << shift) % den;
            d = den;
        } else {
            d = den << (-shift);
            q = num / d;
            rem = num % d;
        }
        up = 0;
        if (mode == 0u) {
            const uint64_t twice = rem + rem;
            up = twice > d || (twice == d && (q & 1u) != 0u);
        } else if (mode == 2u) {
            up = !neg && rem != 0u;
        } else if (mode == 3u) {
            up = neg && rem != 0u;
        }
        if (rem != 0u)
            exv |= GT_FPU_EX_INEXACT;
        if (up)
            ++q;
        if (q == (1ull << 24u)) {
            q >>= 1u;
            ++unbiased;
        }
        if (unbiased >= 128) {
            int to_inf;
            exv |= GT_FPU_EX_OVERFLOW;
            to_inf = mode == 0u || (mode == 2u && !neg) || (mode == 3u && neg);
            if (ex != 0)
                *ex = exv;
            return sign | (to_inf ? GT_FPU_INF : 0x7F7FFFFFu);
        }
        if (ex != 0)
            *ex = exv;
        return sign | ((uint32_t)(unbiased + 127) << 23u) |
               ((uint32_t)q & 0x007FFFFFu);
    } else {
        const int sub_shift = exp2 + 149;
        int exact;
        int above_half = 0;
        int at_half = 0;
        if (sub_shift >= 0) {
            q = (num << sub_shift) / den;
            rem = (num << sub_shift) % den;
            d = den;
        } else {
            const int rsh = -sub_shift;
            if (rsh >= 64) {
                q = 0u;
                rem = num;
                d = 0u;
            } else {
                const int lprod = gt_fpu_bit_width64(den) + rsh;
                if (lprod > 64) {
                    q = 0u;
                    rem = num;
                    d = 0u;
                } else {
                    d = den << rsh;
                    q = num / d;
                    rem = num % d;
                }
            }
        }
        up = 0;
        exact = rem == 0u;
        exv |= GT_FPU_EX_UNDERFLOW;
        if (d == 0u) {
            above_half = 0;
            at_half = 0;
            exact = 0;
        } else {
            const uint64_t twice = rem + rem;
            if (twice > d)
                above_half = 1;
            else if (twice == d)
                at_half = 1;
        }
        if (!exact)
            exv |= GT_FPU_EX_INEXACT;
        if (mode == 0u)
            up = above_half || (at_half && (q & 1u) != 0u);
        else if (mode == 2u)
            up = !neg && !exact;
        else if (mode == 3u)
            up = neg && !exact;
        if (up)
            ++q;
        if (ex != 0)
            *ex = exv;
        if (q >= 0x00800000ull)
            return sign | 0x00800000u;
        return sign | (uint32_t)q;
    }
}

GT_FPU_INLINE uint32_t gt_fpu_add_bits(uint32_t a, uint32_t b,
                                       uint32_t fcr31, uint32_t *next_fcr)
{
    const uint32_t mode = gt_fpu_round_mode(fcr31);
    int neg_a;
    int neg_b;
    int ea;
    int eb;
    uint32_t ma;
    uint32_t mb;
    int xa;
    int xb;
    int large_neg;
    int same_sign;
    uint32_t sign_large;
    int delta;
    uint64_t a_int;
    uint64_t b_int;
    int sticky = 0;
    uint64_t sig;
    uint64_t rounded_num;
    uint32_t ex = 0u;
    uint32_t result;

#ifdef GT_FPU_HOST
    if (gt_fpu_host_ok(a, b, fcr31)) {
        /* The double sum is exact while the exponents are at most 28 apart. */
        const int apart = (int)((a >> 23u) & 0xFFu) - (int)((b >> 23u) & 0xFFu);
        gt_fpu_host_bits x, y, r;
        x.u = a;
        y.u = b;
        r.f = x.f + y.f;
        if (apart >= -28 && apart <= 28 && gt_fpu_is_normal(r.u))
            return gt_fpu_host_finish(r.u, (double)r.f == (double)x.f + (double)y.f, fcr31, next_fcr);
    }
#endif
    if (gt_fpu_any_nan(a, b)) {
        const uint32_t exv = (gt_fpu_is_snan(a) || gt_fpu_is_snan(b)) ? GT_FPU_EX_INVALID : 0u;
        return gt_fpu_finish(gt_fpu_binary_nan(a, b), fcr31, exv, next_fcr);
    }
    {
        const int a_inf = gt_fpu_is_inf(a);
        const int b_inf = gt_fpu_is_inf(b);
        if (a_inf || b_inf) {
            if (a_inf && b_inf && ((a ^ b) & GT_FPU_SIGN) != 0u)
                return gt_fpu_finish(GT_FPU_DEFAULT_NAN, fcr31, GT_FPU_EX_INVALID, next_fcr);
            {
                const uint32_t r = a_inf ? ((a & GT_FPU_SIGN) | GT_FPU_INF)
                                         : ((b & GT_FPU_SIGN) | GT_FPU_INF);
                return gt_fpu_finish(r, fcr31, 0u, next_fcr);
            }
        }
    }
    if (gt_fpu_is_zero(a) && gt_fpu_is_zero(b)) {
        const uint32_t r = ((a & GT_FPU_SIGN) == (b & GT_FPU_SIGN))
                               ? (a & GT_FPU_SIGN)
                               : (mode == 3u ? GT_FPU_SIGN : 0u);
        return gt_fpu_finish(r, fcr31, 0u, next_fcr);
    }
    if (gt_fpu_is_zero(a))
        return gt_fpu_finish(b, fcr31, 0u, next_fcr);
    if (gt_fpu_is_zero(b))
        return gt_fpu_finish(a, fcr31, 0u, next_fcr);

    neg_a = (a & GT_FPU_SIGN) != 0u;
    neg_b = (b & GT_FPU_SIGN) != 0u;
    ea = (int)((a >> 23u) & 0xFFu);
    eb = (int)((b >> 23u) & 0xFFu);
    ma = a & 0x007FFFFFu;
    mb = b & 0x007FFFFFu;
    xa = ea == 0 ? -149 : ea - 150;
    xb = eb == 0 ? -149 : eb - 150;
    if (ea != 0)
        ma |= 0x00800000u;
    if (eb != 0)
        mb |= 0x00800000u;
    large_neg = neg_a;
    same_sign = neg_a == neg_b;
    if (xa < xb || (xa == xb && ma < mb)) {
        int t;
        t = xa; xa = xb; xb = t;
        {
            uint32_t tm = ma; ma = mb; mb = tm;
        }
        large_neg = neg_b;
    }
    sign_large = large_neg ? GT_FPU_SIGN : 0u;
    delta = xa - xb;
    {
        const int kGuard = 32;
        a_int = (uint64_t)ma << kGuard;
        if (delta <= kGuard) {
            b_int = (uint64_t)mb << (kGuard - delta);
        } else {
            const int sh = delta - kGuard;
            if (sh >= 24) {
                b_int = 0u;
                sticky = mb != 0u;
            } else {
                b_int = (uint64_t)mb >> sh;
                sticky = (mb & ((1u << sh) - 1u)) != 0u;
            }
        }
        if (same_sign) {
            sig = a_int + b_int;
        } else {
            sig = a_int - b_int;
            if (sticky) {
                if (sig != 0u)
                    --sig;
                else
                    sticky = 0;
            }
        }
    }
    if (sig == 0u && !sticky) {
        const uint32_t r = same_sign ? sign_large : (mode == 3u ? GT_FPU_SIGN : 0u);
        return gt_fpu_finish(r, fcr31, GT_FPU_EX_UNDERFLOW, next_fcr);
    }
    rounded_num = (sig << 1u) | (sticky ? 1u : 0u);
    result = gt_fpu_round_ratio(sign_large != 0u, rounded_num, 2u, xa - 32, mode, &ex);
    return gt_fpu_finish(gt_fpu_flush_result(result, fcr31), fcr31, ex, next_fcr);
}

GT_FPU_INLINE uint32_t gt_fpu_sub_bits(uint32_t a, uint32_t b,
                                       uint32_t fcr31, uint32_t *next_fcr)
{
    if (gt_fpu_any_nan(a, b)) {
        const uint32_t ex = (gt_fpu_is_snan(a) || gt_fpu_is_snan(b)) ? GT_FPU_EX_INVALID : 0u;
        return gt_fpu_finish(gt_fpu_binary_nan(a, b), fcr31, ex, next_fcr);
    }
    return gt_fpu_add_bits(a, b ^ GT_FPU_SIGN, fcr31, next_fcr);
}

GT_FPU_INLINE uint32_t gt_fpu_mul_bits(uint32_t a, uint32_t b,
                                       uint32_t fcr31, uint32_t *next_fcr)
{
    const uint32_t mode = gt_fpu_round_mode(fcr31);
    const int neg = ((a ^ b) & GT_FPU_SIGN) != 0u;
    const int a_inf = gt_fpu_is_inf(a);
    const int b_inf = gt_fpu_is_inf(b);
    const int a_zero = gt_fpu_is_zero(a);
    const int b_zero = gt_fpu_is_zero(b);
    int ea;
    int eb;
    uint64_t ma;
    uint64_t mb;
    int xa;
    int xb;
    uint32_t ex = 0u;
    uint32_t result;

#ifdef GT_FPU_HOST
    if (gt_fpu_host_ok(a, b, fcr31)) {
        gt_fpu_host_bits x, y, r;
        x.u = a;
        y.u = b;
        r.f = x.f * y.f;
        if (gt_fpu_is_normal(r.u) && (r.u & 0x7FFFFFFFu) != 0x00800000u)
            return gt_fpu_host_finish(r.u, (double)r.f == (double)x.f * (double)y.f, fcr31, next_fcr);
    }
#endif
    if (gt_fpu_any_nan(a, b)) {
        const uint32_t exv = (gt_fpu_is_snan(a) || gt_fpu_is_snan(b)) ? GT_FPU_EX_INVALID : 0u;
        return gt_fpu_finish(gt_fpu_binary_nan(a, b), fcr31, exv, next_fcr);
    }
    if ((a_inf && b_zero) || (b_inf && a_zero))
        return gt_fpu_finish(GT_FPU_DEFAULT_NAN, fcr31, GT_FPU_EX_INVALID, next_fcr);
    if (a_inf || b_inf)
        return gt_fpu_finish((neg ? GT_FPU_SIGN : 0u) | GT_FPU_INF, fcr31, 0u, next_fcr);
    if (a_zero || b_zero)
        return gt_fpu_finish(neg ? GT_FPU_SIGN : 0u, fcr31, 0u, next_fcr);
    ea = (int)((a >> 23u) & 0xFFu);
    eb = (int)((b >> 23u) & 0xFFu);
    ma = a & 0x007FFFFFu;
    mb = b & 0x007FFFFFu;
    xa = ea == 0 ? -149 : ea - 150;
    xb = eb == 0 ? -149 : eb - 150;
    if (ea != 0)
        ma |= 0x00800000u;
    if (eb != 0)
        mb |= 0x00800000u;
    result = gt_fpu_round_ratio(neg, ma * mb, 1u, xa + xb, mode, &ex);
    return gt_fpu_finish(gt_fpu_flush_result(result, fcr31), fcr31, ex, next_fcr);
}

GT_FPU_INLINE uint32_t gt_fpu_div_bits(uint32_t a, uint32_t b,
                                       uint32_t fcr31, uint32_t *next_fcr)
{
    const uint32_t mode = gt_fpu_round_mode(fcr31);
    const int neg = ((a ^ b) & GT_FPU_SIGN) != 0u;
    const int a_inf = gt_fpu_is_inf(a);
    const int b_inf = gt_fpu_is_inf(b);
    const int a_zero = gt_fpu_is_zero(a);
    const int b_zero = gt_fpu_is_zero(b);
    int ea;
    int eb;
    uint64_t ma;
    uint64_t mb;
    int xa;
    int xb;
    uint32_t ex = 0u;
    uint32_t result;

#ifdef GT_FPU_HOST
    if (gt_fpu_host_ok(a, b, fcr31)) {
        gt_fpu_host_bits x, y, r;
        x.u = a;
        y.u = b;
        r.f = x.f / y.f;
        if (gt_fpu_is_normal(r.u) && (r.u & 0x7FFFFFFFu) != 0x00800000u)
            return gt_fpu_host_finish(r.u, (double)r.f * (double)y.f == (double)x.f, fcr31, next_fcr);
    }
#endif
    if (gt_fpu_any_nan(a, b)) {
        const uint32_t exv = (gt_fpu_is_snan(a) || gt_fpu_is_snan(b)) ? GT_FPU_EX_INVALID : 0u;
        return gt_fpu_finish(gt_fpu_binary_nan(a, b), fcr31, exv, next_fcr);
    }
    if ((a_inf && b_inf) || (a_zero && b_zero))
        return gt_fpu_finish(GT_FPU_DEFAULT_NAN, fcr31, GT_FPU_EX_INVALID, next_fcr);
    if (a_inf)
        return gt_fpu_finish((neg ? GT_FPU_SIGN : 0u) | GT_FPU_INF, fcr31, 0u, next_fcr);
    if (b_inf || a_zero)
        return gt_fpu_finish(neg ? GT_FPU_SIGN : 0u, fcr31, 0u, next_fcr);
    if (b_zero)
        return gt_fpu_finish((neg ? GT_FPU_SIGN : 0u) | GT_FPU_INF, fcr31,
                             GT_FPU_EX_DIVZERO, next_fcr);
    ea = (int)((a >> 23u) & 0xFFu);
    eb = (int)((b >> 23u) & 0xFFu);
    ma = a & 0x007FFFFFu;
    mb = b & 0x007FFFFFu;
    xa = ea == 0 ? -149 : ea - 150;
    xb = eb == 0 ? -149 : eb - 150;
    if (ea != 0)
        ma |= 0x00800000u;
    if (eb != 0)
        mb |= 0x00800000u;
    result = gt_fpu_round_ratio(neg, ma, mb, xa - xb, mode, &ex);
    return gt_fpu_finish(gt_fpu_flush_result(result, fcr31), fcr31, ex, next_fcr);
}

GT_FPU_INLINE uint32_t gt_fpu_sqrt_bits(uint32_t a, uint32_t fcr31,
                                        uint32_t *next_fcr)
{
    const uint32_t mode = gt_fpu_round_mode(fcr31);
    const int wr_shift = 19;
    int ea;
    uint64_t m;
    int x;
    int l;
    int sh;
    uint64_t radicand;
    uint64_t q0;
    uint64_t rem;
    int irrational;
    int lq;
    int unbiased;
    int shift;
    uint64_t q;
    uint64_t low;
    uint64_t half;
    int any;
    int up = 0;
    uint32_t r;

#ifdef GT_FPU_HOST
    if (gt_fpu_host_ok(a, a, fcr31) && (a & GT_FPU_SIGN) == 0u) {
        gt_fpu_host_bits x, r;
        x.u = a;
        __asm__("sqrtss %1, %0" : "=x"(r.f) : "x"(x.f));
        return gt_fpu_host_finish(r.u, 1, fcr31, next_fcr); /* sqrt.s never reports inexact */
    }
#endif
    if (gt_fpu_is_nan(a)) {
        const uint32_t ex = gt_fpu_is_snan(a) ? GT_FPU_EX_INVALID : 0u;
        return gt_fpu_finish(gt_fpu_quiet(a), fcr31, ex, next_fcr);
    }
    if (gt_fpu_is_inf(a)) {
        if ((a & GT_FPU_SIGN) != 0u)
            return gt_fpu_finish(GT_FPU_DEFAULT_NAN, fcr31, GT_FPU_EX_INVALID, next_fcr);
        return gt_fpu_finish(GT_FPU_INF, fcr31, 0u, next_fcr);
    }
    if (gt_fpu_is_zero(a))
        return gt_fpu_finish(a, fcr31, 0u, next_fcr);
    if ((a & GT_FPU_SIGN) != 0u)
        return gt_fpu_finish(GT_FPU_DEFAULT_NAN, fcr31, GT_FPU_EX_INVALID, next_fcr);
    ea = (int)((a >> 23u) & 0xFFu);
    m = a & 0x007FFFFFu;
    if (ea == 0) {
        l = gt_fpu_bit_width64(m);
        sh = 24 - l;
        m <<= sh;
        x = -149 - sh;
    } else {
        m |= 0x00800000u;
        x = ea - 150;
    }
    if ((x & 1) != 0) {
        m <<= 1u;
        --x;
    }
    radicand = m << (2 * wr_shift);
    q0 = gt_fpu_sqrt_u64(radicand);
    rem = radicand - q0 * q0;
    irrational = rem != 0u;
    lq = gt_fpu_bit_width64(q0);
    unbiased = x / 2 - wr_shift + (lq - 1);
    shift = lq - 24;
    q = q0 >> shift;
    low = q0 & ((1ull << shift) - 1ull);
    half = 1ull << (shift - 1);
    any = low != 0u || irrational;
    if (mode == 0u)
        up = low > half || (low == half && (irrational || (q & 1u) != 0u));
    else if (mode == 2u)
        up = any;
    if (up)
        ++q;
    if (q == (1ull << 24u)) {
        q >>= 1u;
        ++unbiased;
    }
    r = ((uint32_t)(unbiased + 127) << 23u) | ((uint32_t)q & 0x007FFFFFu);
    return gt_fpu_finish(r, fcr31, 0u, next_fcr);
}

GT_FPU_INLINE uint32_t gt_fpu_abs_bits(uint32_t a)
{
    if (gt_fpu_is_nan(a))
        return a | GT_FPU_QUIET_BIT;
    return a & 0x7FFFFFFFu;
}

GT_FPU_INLINE uint32_t gt_fpu_neg_bits(uint32_t a)
{
    if (gt_fpu_is_nan(a))
        return a | GT_FPU_QUIET_BIT;
    return a ^ GT_FPU_SIGN;
}

GT_FPU_INLINE uint32_t gt_fpu_mov_bits(uint32_t a)
{
    return a;
}

GT_FPU_INLINE uint32_t gt_fpu_abs_bits_fcr(uint32_t a, uint32_t *fcr31)
{
    if (gt_fpu_is_snan(a))
        *fcr31 = gt_fpu_fcsr_with_exceptions(*fcr31, GT_FPU_EX_INVALID);
    return gt_fpu_abs_bits(a);
}

GT_FPU_INLINE uint32_t gt_fpu_neg_bits_fcr(uint32_t a, uint32_t *fcr31)
{
    if (gt_fpu_is_snan(a))
        *fcr31 = gt_fpu_fcsr_with_exceptions(*fcr31, GT_FPU_EX_INVALID);
    return gt_fpu_neg_bits(a);
}

/* Fixed conversion modes: 0 round-nearest-even, 1 trunc, 2 ceil, 3 floor.
 * Dynamic mode 4 uses FCR31 bits 0..1 (0 RN, 1 RZ, 2 RP, 3 RM). */
GT_FPU_INLINE uint32_t gt_fpu_float_to_word_bits(uint32_t a, uint32_t mode,
                                                 uint32_t fcr31,
                                                 uint32_t *next_fcr)
{
    uint32_t rm;
    int neg;
    int ea;
    uint32_t raw_m;
    uint64_t m;
    int x;
    int inex = 0;
    uint64_t q = 0u;
    uint64_t rem = 0u;
    int at_half = 0;
    int above_half = 0;
    int up = 0;
    uint32_t ex;

    if (gt_fpu_is_nan(a))
        return gt_fpu_finish(0x7FFFFFFFu, fcr31, GT_FPU_EX_INVALID, next_fcr);
    if (gt_fpu_is_inf(a))
        return gt_fpu_finish((a & GT_FPU_SIGN) != 0u ? 0x80000000u : 0x7FFFFFFFu, fcr31,
                             GT_FPU_EX_INVALID, next_fcr);
    rm = mode;
    if (mode == 4u)
        rm = fcr31 & 3u;
    neg = (a & GT_FPU_SIGN) != 0u;
    ea = (int)((a >> 23u) & 0xFFu);
    raw_m = a & 0x007FFFFFu;
    if (ea == 0 && raw_m == 0u)
        return gt_fpu_finish(0u, fcr31, 0u, next_fcr);
    if (ea == 158 && neg && raw_m == 0u)
        return gt_fpu_finish(0x80000000u, fcr31, 0u, next_fcr);
    if (ea >= 158)
        return gt_fpu_finish(neg ? 0x80000000u : 0x7FFFFFFFu, fcr31,
                             GT_FPU_EX_INVALID, next_fcr);
    m = raw_m;
    if (ea == 0)
        x = -149;
    else {
        m |= 0x00800000u;
        x = ea - 150;
    }
    if (x >= 0) {
        q = m << x;
    } else {
        const int k = -x;
        if (k > 27) {
            q = 0u;
            rem = m;
            inex = 1;
        } else {
            q = m >> k;
            rem = m & ((1ull << k) - 1ull);
            {
                const uint64_t half = 1ull << (k - 1);
                above_half = rem > half;
                at_half = rem == half;
            }
            inex = rem != 0u;
        }
        if (inex) {
            if (rm == 0u)
                up = above_half || (at_half && (q & 1u) != 0u);
            else if (rm == 2u)
                up = !neg && rem != 0u;
            else if (rm == 3u)
                up = neg && rem != 0u;
            if (up)
                ++q;
        }
    }
    ex = inex ? GT_FPU_EX_INEXACT : 0u;
    if (q == 0u)
        return gt_fpu_finish(0u, fcr31, ex, next_fcr);
    if (!neg) {
        if (q > 0x7FFFFFFFull)
            return gt_fpu_finish(0x7FFFFFFFu, fcr31, GT_FPU_EX_INVALID, next_fcr);
        return gt_fpu_finish((uint32_t)q, fcr31, ex, next_fcr);
    }
    if (q >= 0x80000000ull)
        return gt_fpu_finish(0x80000000u, fcr31, GT_FPU_EX_INVALID, next_fcr);
    return gt_fpu_finish((uint32_t)(0u - (uint32_t)q), fcr31, ex, next_fcr);
}

GT_FPU_INLINE uint32_t gt_fpu_round_w_bits(uint32_t a, uint32_t fcr31)
{
    return gt_fpu_float_to_word_bits(a, 0u, fcr31, 0);
}

GT_FPU_INLINE uint32_t gt_fpu_trunc_w_bits(uint32_t a, uint32_t fcr31)
{
    return gt_fpu_float_to_word_bits(a, 1u, fcr31, 0);
}

GT_FPU_INLINE uint32_t gt_fpu_ceil_w_bits(uint32_t a, uint32_t fcr31)
{
    return gt_fpu_float_to_word_bits(a, 2u, fcr31, 0);
}

GT_FPU_INLINE uint32_t gt_fpu_floor_w_bits(uint32_t a, uint32_t fcr31)
{
    return gt_fpu_float_to_word_bits(a, 3u, fcr31, 0);
}

GT_FPU_INLINE uint32_t gt_fpu_cvt_w_bits(uint32_t a, uint32_t fcr31)
{
    return gt_fpu_float_to_word_bits(a, 4u, fcr31, 0);
}

GT_FPU_INLINE uint32_t gt_fpu_cvt_s_w_bits(uint32_t src, uint32_t fcr31,
                                           uint32_t *next_fcr)
{
    const int32_t value = (int32_t)src;
    int neg;
    uint64_t mag;
    uint32_t ex = 0u;
    uint32_t r;
    if (value == 0)
        return gt_fpu_finish(0u, fcr31, 0u, next_fcr);
#ifdef GT_FPU_HOST
    if (gt_fpu_round_mode(fcr31) == 0u) {
        gt_fpu_host_bits h;
        h.f = (float)value;
        return gt_fpu_host_finish(h.u, (double)h.f == (double)value, fcr31, next_fcr);
    }
#endif
    neg = value < 0;
    mag = neg ? (uint64_t)(-(int64_t)value) : (uint64_t)value;
    r = gt_fpu_round_ratio(neg, mag, 1u, 0, gt_fpu_round_mode(fcr31), &ex);
    return gt_fpu_finish(r, fcr31, ex, next_fcr);
}

#endif
