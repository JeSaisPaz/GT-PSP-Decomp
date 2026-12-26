/* GT PSP EBOOT 0x00352148 - Pre-multiply active matrix by an axis-angle rotation (VFPU) */
#include "p2_vfpu_extra.h"

void vfpu_rotate_axis_00352148(void *self, float angle, float axis_x, float axis_y, float axis_z)
{
    u32 index = gt_vfpu_extra_word_at(self, 0xd10u);
    void *matrix = gt_vfpu_extra_pointer_at(self, 0xd00u + index * 4u);
    u32 low = gt_vfpu_extra_word_at(self, 0xd18u) | gt_vfpu_extra_word_at(self, 0xd20u);
    u32 high = gt_vfpu_extra_word_at(self, 0xd1cu) | gt_vfpu_extra_word_at(self, 0xd24u);

    gt_vfpu_extra_put_word_at(self, 0xd18u, low);
    gt_vfpu_extra_put_word_at(self, 0xd1cu, high);
#if defined(__mips__)
    {
        u32 angle_bits = gt_fpu_bits(angle);
        u32 x_bits = gt_fpu_bits(axis_x);
        u32 y_bits = gt_fpu_bits(axis_y);
        u32 z_bits = gt_fpu_bits(axis_z);
        __asm__ volatile(
            "lv.q C300.q, 0(%0)\n\t"
            "lv.q C310.q, 16(%0)\n\t"
            "lv.q C320.q, 32(%0)\n\t"
            "lv.q C330.q, 48(%0)\n\t"
            "mtv %2, S210.s\n\t"
            "mtv %3, S211.s\n\t"
            "mtv %1, S200.s\n\t"
            "mtv %4, S212.s\n\t"
            "mtv %5, S201.s\n\t"
            "vdot.t S213.s, C210.t, C210.t\n\t"
            "vrsq.s S213.s, S213.s\n\t"
            "vmul.s S202.s, S200.s, S201.s\n\t"
            "vscl.t C210.t, C210.t, S213.s\n\t"
            "vfim.s S200.s, 0.25\n\t"
            "vzero.s S213.s\n\t"
            "vmul.s S201.s, S202.s, S200.s\n\t"
            "vf2iz.s S201.s, S201.s, 0\n\t"
            "vi2f.s S201.s, S201.s, 0\n\t"
            "vfim.s S200.s, 4\n\t"
            "vmul.s S201.s, S201.s, S200.s\n\t"
            "vsub.s S202.s, S202.s, S201.s\n\t"
            "vone.s S203.s\n\t"
            "vrot.p C200.p, S202.s, [s,c]\n\t"
            "vneg.s S202.s, S200.s\n\t"
            "vsub.s S203.s, S203.s, S201.s\n\t"
            "vscl.t C220.t, C210.t, S203.s\n\t"
            "vmov.s S100.s, S201.s\n\t"
            "vscl.q R000.q, C210.q, S220.s\n\t"
            "vmul.s S110.s, S202.s, S212.s\n\t"
            "vscl.q R001.q, C210.q, S221.s\n\t"
            "vmul.s S120.s, S200.s, S211.s\n\t"
            "vscl.q R002.q, C210.q, S222.s\n\t"
            "vmul.s S101.s, S200.s, S212.s\n\t"
            "vidt.q R003.q\n\t"
            "vmov.s S111.s, S201.s\n\t"
            "vmul.s S121.s, S202.s, S210.s\n\t"
            "vmul.s S102.s, S202.s, S211.s\n\t"
            "vmul.s S112.s, S200.s, S210.s\n\t"
            "vmov.s S122.s, S201.s\n\t"
            "vadd.t R000.t, R000.t, R100.t\n\t"
            "vadd.t R001.t, R001.t, R101.t\n\t"
            "vadd.t R002.t, R002.t, R102.t\n\t"
            "vmmul.q M200.q, M300.q, M000.q\n\t"
            "sv.q C200.q, 0(%0)\n\t"
            "sv.q C210.q, 16(%0)\n\t"
            "sv.q C220.q, 32(%0)\n\t"
            "sv.q C230.q, 48(%0)\n\t"
            : : "r"(matrix), "r"(angle_bits), "r"(x_bits), "r"(y_bits), "r"(z_bits),
                "r"(0x3c360b61u) : "memory");
    }
#else
    {
        float axis[3];
        float dot;
        float inv;
        float vx;
        float vy;
        float vz;
        float q;
        float reduced;
        float sine;
        float cosine;
        float neg_sine;
        float one_minus_cos;
        float tx;
        float ty;
        float tz;
        float row0[3];
        float row1[3];
        float row2[3];
        float rotation[16];
        float current[16];
        float result[16];
        int i;

        axis[0] = axis_x;
        axis[1] = axis_y;
        axis[2] = axis_z;
        dot = gt_vfpu_extra_dot3(axis, axis);
        inv = gt_vrsq(dot);
        vx = gt_fpu_mul(axis_x, inv);
        vy = gt_fpu_mul(axis_y, inv);
        vz = gt_fpu_mul(axis_z, inv);
        q = gt_fpu_mul(angle, gt_fpu_from_bits(0x3c360b61u));
        reduced = gt_fpu_mul(q, 0.25f);
        reduced = gt_fpu_cvt_s_w(gt_fpu_trunc_w(reduced));
        reduced = gt_fpu_mul(reduced, 4.0f);
        reduced = gt_fpu_sub(q, reduced);
        gt_vfpu_extra_vrot_sincos(reduced, &sine, &cosine);
        neg_sine = gt_fpu_neg(sine);
        one_minus_cos = gt_fpu_sub(1.0f, cosine);
        tx = gt_fpu_mul(vx, one_minus_cos);
        ty = gt_fpu_mul(vy, one_minus_cos);
        tz = gt_fpu_mul(vz, one_minus_cos);

        row0[0] = gt_fpu_add(gt_fpu_mul(vx, tx), cosine);
        row0[1] = gt_fpu_add(gt_fpu_mul(vy, tx), gt_fpu_mul(neg_sine, vz));
        row0[2] = gt_fpu_add(gt_fpu_mul(vz, tx), gt_fpu_mul(sine, vy));
        row1[0] = gt_fpu_add(gt_fpu_mul(vx, ty), gt_fpu_mul(sine, vz));
        row1[1] = gt_fpu_add(gt_fpu_mul(vy, ty), cosine);
        row1[2] = gt_fpu_add(gt_fpu_mul(vz, ty), gt_fpu_mul(neg_sine, vx));
        row2[0] = gt_fpu_add(gt_fpu_mul(vx, tz), gt_fpu_mul(neg_sine, vy));
        row2[1] = gt_fpu_add(gt_fpu_mul(vy, tz), gt_fpu_mul(sine, vx));
        row2[2] = gt_fpu_add(gt_fpu_mul(vz, tz), cosine);

        rotation[0] = row0[0];
        rotation[1] = row1[0];
        rotation[2] = row2[0];
        rotation[3] = 0.0f;
        rotation[4] = row0[1];
        rotation[5] = row1[1];
        rotation[6] = row2[1];
        rotation[7] = 0.0f;
        rotation[8] = row0[2];
        rotation[9] = row1[2];
        rotation[10] = row2[2];
        rotation[11] = 0.0f;
        rotation[12] = 0.0f;
        rotation[13] = 0.0f;
        rotation[14] = 0.0f;
        rotation[15] = 1.0f;

        for (i = 0; i < 16; ++i) {
            current[i] = gt_vfpu_extra_float_at(matrix, (u32)i * 4u);
        }
        gt_vfpu_extra_mat4_mul(result, current, rotation);
        for (i = 0; i < 16; ++i) {
            gt_vfpu_extra_put_float_at(matrix, (u32)i * 4u, result[i]);
        }
    }
#endif
}
