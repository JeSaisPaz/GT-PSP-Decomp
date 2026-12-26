/* GT PSP EBOOT 0x00353f2c - VFPU 4x4 matrix inverse (cofactor expansion) */
#include "p2_vfpu_prefix.h"

#if !defined(__mips__)
/* Row 0 cofactor of the columns u, v, w (rows 1..3), as two vdot.t. */
static __inline__ float gt_vfpu_cofactor(const float *u, const float *v, const float *w)
{
    float plus = gt_vdot4(gt_fpu_mul(u[1], v[2]), w[3], gt_fpu_mul(u[3], v[1]), w[2],
                          gt_fpu_mul(u[2], v[3]), w[1], 0.0f, 0.0f);
    float minus = gt_vdot4(gt_fpu_mul(u[3], v[2]), w[1], gt_fpu_mul(u[2], v[1]), w[3],
                           gt_fpu_mul(u[1], v[3]), w[2], 0.0f, 0.0f);
    return gt_fpu_sub(plus, minus);
}

static __inline__ float gt_vfpu_det2(const float *u, const float *v, int i, int j)
{
    return gt_fpu_sub(gt_fpu_mul(u[i], v[j]), gt_fpu_mul(v[i], u[j]));
}

/* The 2x2 determinants of the columns u, v as an antisymmetric matrix, times x and y: one row of the adjugate each. */
static __inline__ void gt_vfpu_adjugate_rows(const float *u, const float *v, const float *x, const float *y,
                                             float row_x[4], float row_y[4])
{
    float p1 = gt_vfpu_det2(u, v, 2, 3);
    float p2 = gt_vfpu_det2(u, v, 1, 3);
    float p3 = gt_vfpu_det2(u, v, 1, 2);
    float q0 = gt_vfpu_det2(u, v, 0, 1);
    float q2 = gt_fpu_sub(gt_fpu_mul(u[3], v[0]), gt_fpu_mul(v[3], u[0]));
    float q3 = gt_fpu_sub(gt_fpu_mul(u[2], v[0]), gt_fpu_mul(v[2], u[0]));
    float m[4][4];
    int i;
    m[0][0] = 0.0f; m[1][0] = p1; m[2][0] = gt_fpu_neg(p2); m[3][0] = p3;
    m[0][1] = p1; m[1][1] = 0.0f; m[2][1] = q2; m[3][1] = gt_fpu_neg(q3);
    m[0][2] = p2; m[1][2] = q2; m[2][2] = 0.0f; m[3][2] = q0;
    m[0][3] = p3; m[1][3] = q3; m[2][3] = q0; m[3][3] = 0.0f;
    for (i = 0; i < 4; ++i) {
        row_x[i] = gt_vdot4(m[0][i], x[0], m[1][i], x[1], m[2][i], x[2], m[3][i], x[3]);
        row_y[i] = gt_vdot4(m[0][i], y[0], m[1][i], y[1], m[2][i], y[2], m[3][i], y[3]);
    }
}
#endif

void vfpu_matrix_inverse_00353f2c(float *out, const float *in)
{
#if defined(__mips__)
    u32 det_tmp;
    __asm__ volatile(
        ".set push\n\t"
        ".set noreorder\n\t"
        "lv.q C000.q, 0(%[in])\n\t"
        "lv.q C010.q, 16(%[in])\n\t"
        "lv.q C020.q, 32(%[in])\n\t"
        "lv.q C030.q, 48(%[in])\n\t"
        "vpfxs x,z,y,w\n\t"
        "vpfxt y,x,z,w\n\t"
        "vmul.t C100.t, C011.t, C021.t\n\t"
        "vpfxs x,z,y,w\n\t"
        "vpfxt y,x,z,w\n\t"
        "vmul.t C110.t, C001.t, C021.t\n\t"
        "vpfxs x,z,y,w\n\t"
        "vpfxt y,x,z,w\n\t"
        "vmul.t C120.t, C001.t, C011.t\n\t"
        "vpfxs x,z,y,w\n\t"
        "vpfxt y,x,z,w\n\t"
        "vmul.t C130.t, C001.t, C011.t\n\t"
        "vpfxs z,y,x,w\n\t"
        "vpfxt y,x,z,w\n\t"
        "vmul.t C200.t, C011.t, C021.t\n\t"
        "vpfxs z,y,x,w\n\t"
        "vpfxt y,x,z,w\n\t"
        "vmul.t C210.t, C001.t, C021.t\n\t"
        "vpfxs z,y,x,w\n\t"
        "vpfxt y,x,z,w\n\t"
        "vmul.t C220.t, C001.t, C011.t\n\t"
        "vpfxs z,y,x,w\n\t"
        "vpfxt y,x,z,w\n\t"
        "vmul.t C230.t, C001.t, C011.t\n\t"
        "vpfxt z,y,x,w\n\t"
        "vdot.t S100.s, C100.t, C031.t\n\t"
        "vpfxt z,y,x,w\n\t"
        "vdot.t S110.s, C110.t, C031.t\n\t"
        "vpfxt z,y,x,w\n\t"
        "vdot.t S120.s, C120.t, C031.t\n\t"
        "vpfxt z,y,x,w\n\t"
        "vdot.t S130.s, C130.t, C021.t\n\t"
        "vpfxt x,z,y,w\n\t"
        "vdot.t S200.s, C200.t, C031.t\n\t"
        "vpfxt x,z,y,w\n\t"
        "vdot.t S210.s, C210.t, C031.t\n\t"
        "vpfxt x,z,y,w\n\t"
        "vdot.t S220.s, C220.t, C031.t\n\t"
        "vpfxt x,z,y,w\n\t"
        "vdot.t S230.s, C230.t, C021.t\n\t"
        "vsub.q R100.q, R100.q, R200.q\n\t"
        "vmul.q R101.q, R000.q, R100.q\n\t"
        "vpfxs x,-y,z,-w\n\t"
        "vfad.q S200.s, R101.q\n\t"
        "vcmp.s EZ, S200.s, S200.s\n\t"
        "mfv %[det], S200.s\n\t"
        "bvt 0, 1f\n\t"
        "nop\n\t"
        "vpfxs 0,z,y,y\n\t"
        "vpfxt 0,w,w,z\n\t"
        "vmul.q C100.q, C020.q, C030.q\n\t"
        "vpfxs x,0,w,z\n\t"
        "vpfxt y,0,x,x\n\t"
        "vmul.q C110.q, C020.q, C030.q\n\t"
        "vpfxs 0,z,y,y\n\t"
        "vpfxt 0,w,w,z\n\t"
        "vmul.q C120.q, C030.q, C020.q\n\t"
        "vpfxs x,0,w,z\n\t"
        "vpfxt y,0,x,x\n\t"
        "vmul.q C130.q, C030.q, C020.q\n\t"
        "vsub.q C100.q, C100.q, C120.q\n\t"
        "vsub.q C110.q, C110.q, C130.q\n\t"
        "vmov.p R122.p, R100.p\n\t"
        "vmov.p R123.p, C110.p\n\t"
        "vpfxs x,-y,z,w\n\t"
        "vmov.t R110.t, C101.t\n\t"
        "vpfxs x,-y,z,w\n\t"
        "vmov.p R121.p, C112.p\n\t"
        "vtfm4.q R200.q, E100.q, C010.q\n\t"
        "vtfm4.q R201.q, E100.q, C000.q\n\t"
        "vpfxs 0,z,y,y\n\t"
        "vpfxt 0,w,w,z\n\t"
        "vmul.q C100.q, C000.q, C010.q\n\t"
        "vpfxs x,0,w,z\n\t"
        "vpfxt y,0,x,x\n\t"
        "vmul.q C110.q, C000.q, C010.q\n\t"
        "vpfxs 0,z,y,y\n\t"
        "vpfxt 0,w,w,z\n\t"
        "vmul.q C120.q, C010.q, C000.q\n\t"
        "vpfxs x,0,w,z\n\t"
        "vpfxt y,0,x,x\n\t"
        "vmul.q C130.q, C010.q, C000.q\n\t"
        "vsub.q C100.q, C100.q, C120.q\n\t"
        "vsub.q C110.q, C110.q, C130.q\n\t"
        "vmov.p R122.p, R100.p\n\t"
        "vmov.p R123.p, C110.p\n\t"
        "vpfxs x,-y,z,w\n\t"
        "vmov.t R110.t, C101.t\n\t"
        "vpfxs x,-y,z,w\n\t"
        "vmov.p R121.p, C112.p\n\t"
        "vtfm4.q R202.q, E100.q, C030.q\n\t"
        "vtfm4.q R203.q, E100.q, C020.q\n\t"
        "vpfxd m,,m,\n\t"
        "vneg.q C200.q, C200.q\n\t"
        "vpfxd ,m,,m\n\t"
        "vneg.q C210.q, C210.q\n\t"
        "vpfxd m,,m,\n\t"
        "vneg.q C220.q, C220.q\n\t"
        "vpfxd ,m,,m\n\t"
        "vneg.q C230.q, C230.q\n\t"
        "mtv %[det], S000.s\n\t"
        "vrcp.s S000.s, S000.s\n\t"
        "vmscl.q E200.q, E200.q, S000.s\n\t"
        "sv.q C200.q, 0(%[out])\n\t"
        "sv.q C210.q, 16(%[out])\n\t"
        "sv.q C220.q, 32(%[out])\n\t"
        "sv.q C230.q, 48(%[out])\n\t"
        "1:\n\t"
        ".set pop\n\t"
        : [det] "=&r"(det_tmp)
        : [out] "r"(out), [in] "r"(in)
        : "memory");
#else
    float m[16];
    const float *a = m;
    const float *b = m + 4;
    const float *c = m + 8;
    const float *d = m + 12;
    float row[4][4];
    float det;
    float inverse;
    int i;
    int j;

    __builtin_memcpy(m, in, sizeof(m));
    det = gt_fpu_sub(gt_fpu_mul(a[0], gt_vfpu_cofactor(b, c, d)), gt_fpu_mul(b[0], gt_vfpu_cofactor(a, c, d)));
    det = gt_fpu_add(det, gt_fpu_mul(c[0], gt_vfpu_cofactor(a, b, d)));
    det = gt_fpu_sub(det, gt_fpu_mul(d[0], gt_vfpu_cofactor(a, b, c)));
    if (det == 0.0f) {
        return;
    }
    gt_vfpu_adjugate_rows(c, d, b, a, row[0], row[1]);
    gt_vfpu_adjugate_rows(a, b, d, c, row[2], row[3]);
    inverse = gt_vrcp(det);
    for (i = 0; i < 4; ++i) {
        for (j = 0; j < 4; ++j) {
            float x = row[j][i];
            if (((i + j) & 1) != 0) {
                x = gt_fpu_neg(x);
            }
            out[i * 4 + j] = gt_fpu_mul(x, inverse);
        }
    }
#endif
}
