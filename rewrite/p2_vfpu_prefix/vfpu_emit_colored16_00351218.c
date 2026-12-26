/* GT PSP EBOOT 0x00351218 - VFPU transform two 2D pairs and emit a packed color/GE command */
#include "p2_vfpu_prefix.h"

#if !defined(__mips__)
static __inline__ s32 vfpu_f2i_mode16(float value)
{
    u32 bits = gt_fpu_bits(value);
    u32 mag = bits & 0x7fffffffu;
    double scaled;
    double rounded;
    s32 truncated;
    double fraction;

    if (mag > 0x7f800000u) {
        return 2147483647;
    }
    scaled = (double)gt_fpu_mul(value, 65536.0f);
    if (scaled > 2147483647.0) {
        return 2147483647;
    }
    if (scaled <= -2147483648.0) {
        return -2147483647 - 1;
    }
    truncated = (s32)scaled;
    fraction = scaled - (double)truncated;
    if (fraction > 0.5 || (fraction == 0.5 && (truncated & 1) != 0)) {
        return truncated + 1;
    }
    if (fraction < -0.5 || (fraction == -0.5 && (truncated & 1) != 0)) {
        return truncated - 1;
    }
    rounded = (double)truncated;
    return (s32)rounded;
}

static __inline__ u32 vfpu_pack_s16_pair(float a, float b)
{
    u32 ha = ((u32)vfpu_f2i_mode16(a) >> 16) & 0xffffu;
    u32 hb = ((u32)vfpu_f2i_mode16(b) >> 16) & 0xffffu;
    return ha | (hb << 16);
}
#endif

void vfpu_emit_colored16_00351218(float f12, float f13, float f14, float f15,
                                 float f16, float f17, float f18, float f19)
{
#if defined(__mips__)
    u32 b12 = gt_fpu_bits(f12);
    u32 b13 = gt_fpu_bits(f13);
    u32 b14 = gt_fpu_bits(f14);
    u32 b15 = gt_fpu_bits(f15);
    u32 b16 = gt_fpu_bits(f16);
    u32 b17 = gt_fpu_bits(f17);
    u32 b18 = gt_fpu_bits(f18);
    u32 b19 = gt_fpu_bits(f19);
    u32 buf[24];
    u32 v2, v3, v4, v5;

    __asm__ volatile(
        "sv.q C400.q, 0(%[buf])\n\t"
        "sv.q C410.q, 16(%[buf])\n\t"
        "sv.q C420.q, 32(%[buf])\n\t"
        "sv.q C430.q, 48(%[buf])\n\t"
        "lv.q C400.q, 368(%[state])\n\t"
        "lv.q C000.q, 384(%[state])\n\t"
        "mtv %[b12], S010.s\n\t"
        "mtv %[b13], S011.s\n\t"
        "mtv %[b14], S012.s\n\t"
        "mtv %[b15], S013.s\n\t"
        "vpfxt x,y,x,y\n\t"
        "vmul.q C400.q, C010.q, C400.q\n\t"
        "mtv %[b16], S010.s\n\t"
        "mtv %[b17], S011.s\n\t"
        "mtv %[b18], S012.s\n\t"
        "mtv %[b19], S013.s\n\t"
        "vpfxt x,y,x,y\n\t"
        "vadd.q C400.q, C400.q, C000.q\n\t"
        "vf2in.q C410.q, C010.q, 16\n\t"
        "vf2in.q C400.q, C400.q, 16\n\t"
        "sv.q C400.q, 64(%[buf])\n\t"
        "sv.q C410.q, 80(%[buf])\n\t"
        : : [state] "r"(gen_arru8_00568e00), [buf] "r"(buf),
            [b12] "r"(b12), [b13] "r"(b13), [b14] "r"(b14), [b15] "r"(b15),
            [b16] "r"(b16), [b17] "r"(b17), [b18] "r"(b18), [b19] "r"(b19)
        : "memory");

    FUN_00355118(gen_arru8_00568e00, 0xbfdu);

    __asm__ volatile(
        "lv.q C400.q, 64(%[buf])\n\t"
        "lv.q C410.q, 80(%[buf])\n\t"
        "vi2s.q C410.p, C410.q\n\t"
        "vi2s.q C400.p, C400.q\n\t"
        "vmov.q C430.q, C410.q\n\t"
        "vmov.q C420.q, C400.q\n\t"
        "mfv %[v4], S410.s\n\t"
        "mfv %[v5], S431.s\n\t"
        "mfv %[v2], S400.s\n\t"
        "mfv %[v3], S421.s\n\t"
        "lv.q C430.q, 48(%[buf])\n\t"
        "lv.q C410.q, 16(%[buf])\n\t"
        "lv.q C400.q, 0(%[buf])\n\t"
        "lv.q C420.q, 32(%[buf])\n\t"
        : [v2] "=&r"(v2), [v3] "=&r"(v3), [v4] "=&r"(v4), [v5] "=&r"(v5)
        : [buf] "r"(buf)
        : "memory");

    FUN_003512ec(gen_arru8_00568e00, v2, v3, v4, v5);
#else
    float sx[4];
    float tx[4];
    float c400[4];
    float c410[4];
    u32 v2, v3, v4, v5;

    __builtin_memcpy(sx, gen_arru8_00568e00 + 0x170, sizeof(sx));
    __builtin_memcpy(tx, gen_arru8_00568e00 + 0x180, sizeof(tx));

    c400[0] = gt_fpu_add(gt_fpu_mul(f12, sx[0]), tx[0]);
    c400[1] = gt_fpu_add(gt_fpu_mul(f13, sx[1]), tx[1]);
    c400[2] = gt_fpu_add(gt_fpu_mul(f14, sx[0]), tx[0]);
    c400[3] = gt_fpu_add(gt_fpu_mul(f15, sx[1]), tx[1]);

    c410[0] = f16;
    c410[1] = f17;
    c410[2] = f18;
    c410[3] = f19;

    v2 = vfpu_pack_s16_pair(c400[0], c400[1]);
    v3 = vfpu_pack_s16_pair(c400[2], c400[3]);
    v4 = vfpu_pack_s16_pair(c410[0], c410[1]);
    v5 = vfpu_pack_s16_pair(c410[2], c410[3]);

    FUN_00355118(gen_arru8_00568e00, 0xbfdu);
    FUN_003512ec(gen_arru8_00568e00, v2, v3, v4, v5);
#endif
}
