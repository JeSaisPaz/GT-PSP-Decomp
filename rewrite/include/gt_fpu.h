/* Exact Allegrex scalar FPU helpers for readable C rewrites (both targets).
 *
 * psp-gcc lowers plain unary `-f` to a GPR sign-bit xor (not neg.s), may swap
 * commutative add.s/mul.s operands (changing the hardware first-operand NaN
 * tie choice), and lowers conversions/casts arbitrarily.  psp_recomp can only
 * make those exact when the MIPS instruction reaches it unchanged, so every
 * helper below emits the exact Allegrex instruction on the PSP target.  The
 * host target uses the same bit-exact ruleset as runtime/vfpu/fpu_ops.hpp
 * (shared implementation in runtime/vfpu/fpu_c.h).
 *
 * Hardware-verified rules (PSP probe work/hw/vfpu/fpu.bin):
 *   - signaling NaN wins over quiet NaN, ties pick the first operand, result
 *     is quieted keeping sign/payload; invalid operations give 0x7FC00000.
 *   - abs/neg quiet signaling NaNs; neg keeps the NaN's sign bit.
 *   - operations use the live FCR31 rounding mode on PSP; conversions reduce
 *     to the measured word result (NaN/+ovf -> 0x7fffffff, -ovf -> 0x80000000).
 */
#ifndef GT_FPU_H
#define GT_FPU_H

#include "gt_types.h"

static __inline__ __attribute__((unused)) u32 gt_fpu_bits(float f)
{
    u32 u;
    __builtin_memcpy(&u, &f, 4);
    return u;
}

static __inline__ __attribute__((unused)) float gt_fpu_from_bits(u32 u)
{
    float f;
    __builtin_memcpy(&f, &u, 4);
    return f;
}

#if defined(__mips__)
static __inline__ __attribute__((unused)) float gt_fpu_abs(float x)
{
    float y;
    __asm__ volatile("abs.s %0, %1" : "=f"(y) : "f"(x));
    return y;
}

static __inline__ __attribute__((unused)) float gt_fpu_neg(float x)
{
    float y;
    __asm__ volatile("neg.s %0, %1" : "=f"(y) : "f"(x));
    return y;
}

static __inline__ __attribute__((unused)) float gt_fpu_mov(float x)
{
    float y;
    __asm__ volatile("mov.s %0, %1" : "=f"(y) : "f"(x));
    return y;
}

static __inline__ __attribute__((unused)) float gt_fpu_add(float a, float b)
{
    float y;
    __asm__ volatile("add.s %0, %1, %2" : "=f"(y) : "f"(a), "f"(b));
    return y;
}

static __inline__ __attribute__((unused)) float gt_fpu_sub(float a, float b)
{
    float y;
    __asm__ volatile("sub.s %0, %1, %2" : "=f"(y) : "f"(a), "f"(b));
    return y;
}

static __inline__ __attribute__((unused)) float gt_fpu_mul(float a, float b)
{
    float y;
    __asm__ volatile("mul.s %0, %1, %2" : "=f"(y) : "f"(a), "f"(b));
    return y;
}

static __inline__ __attribute__((unused)) float gt_fpu_div(float a, float b)
{
    float y;
    __asm__ volatile("div.s %0, %1, %2" : "=f"(y) : "f"(a), "f"(b));
    return y;
}

static __inline__ __attribute__((unused)) float gt_fpu_sqrt(float x)
{
    float y;
    __asm__ volatile("sqrt.s %0, %1" : "=f"(y) : "f"(x));
    return y;
}

static __inline__ __attribute__((unused)) s32 gt_fpu_round_w(float x)
{
    float t;
    s32 y;
    __asm__ volatile("round.w.s %0, %1" : "=f"(t) : "f"(x));
    __builtin_memcpy(&y, &t, 4);
    return y;
}

static __inline__ __attribute__((unused)) s32 gt_fpu_trunc_w(float x)
{
    float t;
    s32 y;
    __asm__ volatile("trunc.w.s %0, %1" : "=f"(t) : "f"(x));
    __builtin_memcpy(&y, &t, 4);
    return y;
}

static __inline__ __attribute__((unused)) s32 gt_fpu_ceil_w(float x)
{
    float t;
    s32 y;
    __asm__ volatile("ceil.w.s %0, %1" : "=f"(t) : "f"(x));
    __builtin_memcpy(&y, &t, 4);
    return y;
}

static __inline__ __attribute__((unused)) s32 gt_fpu_floor_w(float x)
{
    float t;
    s32 y;
    __asm__ volatile("floor.w.s %0, %1" : "=f"(t) : "f"(x));
    __builtin_memcpy(&y, &t, 4);
    return y;
}

static __inline__ __attribute__((unused)) s32 gt_fpu_cvt_w(float x)
{
    float t;
    s32 y;
    __asm__ volatile("cvt.w.s %0, %1" : "=f"(t) : "f"(x));
    __builtin_memcpy(&y, &t, 4);
    return y;
}

static __inline__ __attribute__((unused)) float gt_fpu_cvt_s_w(s32 x)
{
    float y;
    __asm__ volatile("mtc1 %1, %0\n\tcvt.s.w %0, %0" : "=&f"(y) : "r"(x));
    return y;
}

/* a0*b0 + a1*b1 + a2*b2 + a3*b3 of code the EBOOT runs as vdot/vtfm; the hosts below round it as the VFPU does. */
static __inline__ __attribute__((unused)) float gt_vdot4(float a0, float b0, float a1, float b1, float a2, float b2, float a3, float b3)
{
    return gt_fpu_add(gt_fpu_add(gt_fpu_mul(a0, b0), gt_fpu_mul(a1, b1)),
                      gt_fpu_add(gt_fpu_mul(a2, b2), gt_fpu_mul(a3, b3)));
}
#else
#include "../../runtime/vfpu/fpu_c.h"

static __inline__ __attribute__((unused)) float gt_fpu_abs(float x)
{
    return gt_fpu_from_bits(gt_fpu_abs_bits(gt_fpu_bits(x)));
}

static __inline__ __attribute__((unused)) float gt_fpu_neg(float x)
{
    return gt_fpu_from_bits(gt_fpu_neg_bits(gt_fpu_bits(x)));
}

static __inline__ __attribute__((unused)) float gt_fpu_mov(float x)
{
    return gt_fpu_from_bits(gt_fpu_mov_bits(gt_fpu_bits(x)));
}

static __inline__ __attribute__((unused)) float gt_fpu_add(float a, float b)
{
    return gt_fpu_from_bits(gt_fpu_add_bits(gt_fpu_bits(a), gt_fpu_bits(b), 0u, 0));
}

static __inline__ __attribute__((unused)) float gt_fpu_sub(float a, float b)
{
    return gt_fpu_from_bits(gt_fpu_sub_bits(gt_fpu_bits(a), gt_fpu_bits(b), 0u, 0));
}

static __inline__ __attribute__((unused)) float gt_fpu_mul(float a, float b)
{
    return gt_fpu_from_bits(gt_fpu_mul_bits(gt_fpu_bits(a), gt_fpu_bits(b), 0u, 0));
}

static __inline__ __attribute__((unused)) float gt_fpu_div(float a, float b)
{
    return gt_fpu_from_bits(gt_fpu_div_bits(gt_fpu_bits(a), gt_fpu_bits(b), 0u, 0));
}

static __inline__ __attribute__((unused)) float gt_fpu_sqrt(float x)
{
    return gt_fpu_from_bits(gt_fpu_sqrt_bits(gt_fpu_bits(x), 0u, 0));
}

static __inline__ __attribute__((unused)) s32 gt_fpu_round_w(float x)
{
    u32 u = gt_fpu_round_w_bits(gt_fpu_bits(x), 0u);
    s32 y;
    __builtin_memcpy(&y, &u, 4);
    return y;
}

static __inline__ __attribute__((unused)) s32 gt_fpu_trunc_w(float x)
{
    u32 u = gt_fpu_trunc_w_bits(gt_fpu_bits(x), 0u);
    s32 y;
    __builtin_memcpy(&y, &u, 4);
    return y;
}

static __inline__ __attribute__((unused)) s32 gt_fpu_ceil_w(float x)
{
    u32 u = gt_fpu_ceil_w_bits(gt_fpu_bits(x), 0u);
    s32 y;
    __builtin_memcpy(&y, &u, 4);
    return y;
}

static __inline__ __attribute__((unused)) s32 gt_fpu_floor_w(float x)
{
    u32 u = gt_fpu_floor_w_bits(gt_fpu_bits(x), 0u);
    s32 y;
    __builtin_memcpy(&y, &u, 4);
    return y;
}

static __inline__ __attribute__((unused)) s32 gt_fpu_cvt_w(float x)
{
    u32 u = gt_fpu_cvt_w_bits(gt_fpu_bits(x), 0u);
    s32 y;
    __builtin_memcpy(&y, &u, 4);
    return y;
}

static __inline__ __attribute__((unused)) float gt_fpu_cvt_s_w(s32 x)
{
    return gt_fpu_from_bits(gt_fpu_cvt_s_w_bits((u32)x, 0u, 0));
}
/* VFPU operations with their own rounding or approximation (hardware model in runtime/vfpu/vfpu.cpp). */
extern u32 gt_vfpu_c_dot(const u32 *a, const u32 *b);
extern void gt_vfpu_c_sincos(u32 quarter_turns, u32 *sin_out, u32 *cos_out);
extern u32 gt_vfpu_c_exp2(u32 x);
extern u32 gt_vfpu_c_rcp(u32 x);
extern u32 gt_vfpu_c_rsq(u32 x);
extern u32 gt_vfpu_c_sqrt(u32 x);

/* vdot/vtfm/vmmul lane: a0*b0 + a1*b1 + a2*b2 + a3*b3, rounded once. */
static __inline__ __attribute__((unused)) float gt_vdot4(float a0, float b0, float a1, float b1, float a2, float b2, float a3, float b3)
{
    u32 a[4];
    u32 b[4];
    a[0] = gt_fpu_bits(a0);
    a[1] = gt_fpu_bits(a1);
    a[2] = gt_fpu_bits(a2);
    a[3] = gt_fpu_bits(a3);
    b[0] = gt_fpu_bits(b0);
    b[1] = gt_fpu_bits(b1);
    b[2] = gt_fpu_bits(b2);
    b[3] = gt_fpu_bits(b3);
    return gt_fpu_from_bits(gt_vfpu_c_dot(a, b));
}

/* vrot: sine and cosine of an angle in quarter turns. */
static __inline__ __attribute__((unused)) void gt_vsincos(float quarter_turns, float *sin_out, float *cos_out)
{
    u32 s;
    u32 c;
    gt_vfpu_c_sincos(gt_fpu_bits(quarter_turns), &s, &c);
    *sin_out = gt_fpu_from_bits(s);
    *cos_out = gt_fpu_from_bits(c);
}

static __inline__ __attribute__((unused)) float gt_vexp2(float x) { return gt_fpu_from_bits(gt_vfpu_c_exp2(gt_fpu_bits(x))); }
static __inline__ __attribute__((unused)) float gt_vrcp(float x) { return gt_fpu_from_bits(gt_vfpu_c_rcp(gt_fpu_bits(x))); }
static __inline__ __attribute__((unused)) float gt_vrsq(float x) { return gt_fpu_from_bits(gt_vfpu_c_rsq(gt_fpu_bits(x))); }
static __inline__ __attribute__((unused)) float gt_vsqrt(float x) { return gt_fpu_from_bits(gt_vfpu_c_sqrt(gt_fpu_bits(x))); }
#endif

#endif
