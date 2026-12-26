/* GT PSP EBOOT 0x00351bc0 - VFPU eight-corner box clip test */
#include "p2_vfpu_prefix.h"

#if defined(__mips__)
static __inline__ void clip_corner_mask(const float *matrix, float x, float y, float z,
                                        u32 *out_pos, u32 *out_neg)
{
    u32 bx = gt_fpu_bits(x);
    u32 by = gt_fpu_bits(y);
    u32 bz = gt_fpu_bits(z);
    u32 m0;
    u32 m1;
    __asm__ volatile(
        "lv.q C100.q, 0(%[mat])\n\t"
        "lv.q C110.q, 16(%[mat])\n\t"
        "lv.q C120.q, 32(%[mat])\n\t"
        "lv.q C130.q, 48(%[mat])\n\t"
        "mtv %[bx], S010.s\n\t"
        "mtv %[by], S011.s\n\t"
        "mtv %[bz], S012.s\n\t"
        "vhtfm4.q C000.q, E100.q, C010.q\n\t"
        "vpfxs w,w,w,w\n\t"
        "vsub.q C010.q, C000.q, C000.q\n\t"
        "vpfxs w,w,w,w\n\t"
        "vadd.q C000.q, C000.q, C000.q\n\t"
        "vi2c.q S000.s, C000.q\n\t"
        "vi2c.q S001.s, C010.q\n\t"
        "mfv %[m0], S000.s\n\t"
        "mfv %[m1], S001.s\n\t"
        : [m0] "=&r"(m0), [m1] "=&r"(m1)
        : [mat] "r"(matrix), [bx] "r"(bx), [by] "r"(by), [bz] "r"(bz)
        : "memory");
    *out_pos = m0 & 0x00808080u;
    *out_neg = m1 & 0x00808080u;
}
#endif

#if !defined(__mips__)
static __inline__ u32 vfpu_pack_vi2c4(const float v[4])
{
    u32 out = 0;
    int i;
    for (i = 0; i < 4; ++i) {
        out |= ((gt_fpu_bits(v[i]) >> 24) & 0xffu) << (8 * i);
    }
    return out;
}

static __inline__ void vfpu_clip_corner_host(const float m[16], float x, float y, float z,
                                              u32 *pos_mask, u32 *neg_mask)
{
    float q[4];
    float p[4];
    float n[4];
    int i;

    for (i = 0; i < 4; ++i) {
        q[i] = gt_vdot4(m[0 * 4 + i], x, m[1 * 4 + i], y, m[2 * 4 + i], z, m[3 * 4 + i], 1.0f);
    }
    for (i = 0; i < 4; ++i) {
        p[i] = gt_fpu_add(q[3], q[i]);
        n[i] = gt_fpu_sub(q[3], q[i]);
    }
    *pos_mask = vfpu_pack_vi2c4(p) & 0x00808080u;
    *neg_mask = vfpu_pack_vi2c4(n) & 0x00808080u;
}
#endif

u32 vfpu_clip_box_00351bc0(void *cmd_block, const float *corner0, const float *corner1)
{
    const float *matrix;
    const float *corner_a = corner0;
    const float *corner_b = corner1;
#if defined(__mips__)
    /* The PSP entry carries the two box corners in VFPU C000 / C010;
     * the explicit pointers are used by the scalar host path. */
    float incoming[8] __attribute__((aligned(16)));
    float corner_a_buf[3];
    float corner_b_buf[3];
#endif
    u32 pos_mask = 0u;
    u32 neg_mask = 0u;
    int corner;

#if defined(__mips__)
    __asm__ volatile(
        "sv.q C000.q, 0(%[buf])\n\t"
        "sv.q C010.q, 16(%[buf])\n\t"
        : : [buf] "r"(incoming) : "memory");
    __builtin_memcpy(corner_a_buf, incoming, 12);
    __builtin_memcpy(corner_b_buf, incoming + 4, 12);
    corner_a = corner_a_buf;
    corner_b = corner_b_buf;
    (void)corner0;
    (void)corner1;
#endif
    matrix = FUN_00352c34(cmd_block);

    for (corner = 0; corner < 8; ++corner) {
        const float *c[2];
        int ix;
        int iy;
        int iz;
        float x;
        float y;
        float z;
        u32 p_mask;
        u32 n_mask;

        {
            int b0 = corner & 1;
            int b1 = (corner >> 1) & 1;
            int b2 = (corner >> 2) & 1;
            ix = b0;
            iy = b0 ^ b2;
            iz = b0 ^ b1;
        }
        c[0] = corner_a;
        c[1] = corner_b;
        x = c[ix][0];
        y = c[iy][1];
        z = c[iz][2];
#if defined(__mips__)
        clip_corner_mask(matrix, x, y, z, &p_mask, &n_mask);
#else
        vfpu_clip_corner_host(matrix, x, y, z, &p_mask, &n_mask);
#endif
        if (corner == 0) {
            pos_mask = p_mask;
            neg_mask = n_mask;
        } else {
            pos_mask &= p_mask;
            neg_mask &= n_mask;
        }
        if ((pos_mask | neg_mask) == 0u) {
            return 1u;
        }
    }
    return 0u;
}
