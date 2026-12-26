/* GT PSP EBOOT (EU UCES01245 v2.00) - VFPU pack/convert/vector helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_P2_VFPU_PACK_H
#define GT_P2_VFPU_PACK_H

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

/* Global GU state block (EBOOT 0x00568e00 / vaddr 0x08D6CE00). */
extern u8 gen_arru8_00568e00[];

/* vsat0 lane: clamp to [0, 1] (NaN and positive values otherwise pass through). */
static __inline__ __attribute__((unused)) float gt_vfpu_sat0(float x)
{
    return x <= 0.0f ? 0.0f : (x > 1.0f ? 1.0f : x);
}

/* Round to nearest integer, ties to even (VFPU vf2in). */
static __inline__ __attribute__((unused)) s32 gt_vfpu_round_ties_even(double value)
{
    s32 truncated;
    double fraction;

    if (value != value) {
        return 2147483647;
    }
    if (value > 2147483647.0) {
        return 2147483647;
    }
    if (value <= -2147483648.0) {
        return -2147483647 - 1;
    }
    truncated = (s32)value;
    fraction = value - (double)truncated;
    if (fraction > 0.5 || (fraction == 0.5 && (truncated & 1) != 0)) {
        truncated++;
    } else if (fraction < -0.5 || (fraction == -0.5 && (truncated & 1) != 0)) {
        truncated--;
    }
    return truncated;
}

/* Pack four VFPU float colour lanes (clamped to [0,1], scaled by 255, optionally
 * multiplying lane 3 by alpha, converted with 23 fractional bits, then vi2uc). */
static __inline__ __attribute__((unused)) u32 gt_vfpu_pack_rgba_lanes(const float lanes[4], float alpha, int apply_alpha, int round_nearest)
{
    u32 packed = 0u;
    int i;

    for (i = 0; i < 4; ++i) {
        float c = gt_vfpu_sat0(lanes[i]);
        float scaled = gt_fpu_mul(c, 255.0f);
        float fixed;
        s32 iv;
        u32 byte_v;

        if (apply_alpha && i == 3) {
            scaled = gt_fpu_mul(scaled, alpha);
        }
        fixed = gt_fpu_mul(scaled, 8388608.0f);
        if (round_nearest) {
            iv = gt_vfpu_round_ties_even((double)fixed);
        } else {
            iv = gt_fpu_trunc_w(fixed);
        }
        byte_v = iv < 0 ? 0u : ((((u32)iv) >> 23) & 0xffu);
        packed |= byte_v << (8 * i);
    }
    return packed;
}

/* Reduce an angle in radians to quarter-turn units for VFPU vrot (x * 2/pi, then
 * subtract trunc(x/4) * 4). */
static __inline__ __attribute__((unused)) float gt_vfpu_reduce_quarter_turns(float angle)
{
    float full = gt_fpu_mul(angle, gt_fpu_from_bits(0x3C360B61u));
    float quarter = gt_fpu_mul(full, 0.25f);
    s32 turns = gt_fpu_trunc_w(quarter);
    float turns_f = gt_fpu_cvt_s_w(turns);
    float shift = gt_fpu_mul(turns_f, 4.0f);
    return gt_fpu_sub(full, shift);
}

/* VFPU vrot.p [s,c] / [-s,c]: sin and cos of a quarter-turn angle. */
static __inline__ __attribute__((unused)) void gt_vfpu_vrot_sincos(float quarter_turns, float *sin_out, float *cos_out)
{
#if defined(__mips__)
    float sine;
    float cosine;
    __asm__ volatile(
        "mtv %2, S002.s\n\t"
        "vrot.p C000.p, S002.s, [s,c]\n\t"
        "sv.s S000.s, %0\n\t"
        "sv.s S001.s, %1\n\t"
        : "=m"(sine), "=m"(cosine) : "r"(gt_fpu_bits(quarter_turns)) : "memory"
    );
    *sin_out = sine;
    *cos_out = cosine;
#else
    gt_vsincos(quarter_turns, sin_out, cos_out);
#endif
}

void vfpu_unpack_bytes_001601dc(float *out, u32 packed);
u32 vfpu_pack_rgba_trunc_0016022c(const float *rgba);
u32 vfpu_pack_rgba_alpha_trunc_00160254(float alpha, const float *rgba);
u32 vfpu_pack_rgba_trunc4_00248df4(float r, float g, float b, float a);
u32 vfpu_pack_rgba_round_00353df4(float r, float g, float b, float a);
void vfpu_pack_rgba_round_gustate_00356838(float r, float g, float b, float a);
void vfpu_angle_sincos_003540f0(float angle, float *sin_out, float *cos_out);
float vfpu_angle_cos_00354178(float angle);
void vfpu_tfm2x3_translation_001bfda8(float x, float y, float *m);
void vfpu_rotate_2x2_001bfdf0(float degrees, float *m);

#endif
