/* GT PSP EBOOT 0x001383E4 - build the three axis vectors from the three Euler angle records. */
#include "r3_leaves.h"

void leaf_001383e4_axis_rotation_matrix(R3TripleFloat *x_axis, R3TripleFloat *y_axis, R3TripleFloat *z_axis,
                                        const float *angle_x, const float *angle_y, const float *angle_z)
{
    float s0, c0, s1, c1, s2, c2;
    float s0c1, s0s1, y0, y1, z1, z0;

    r3_fn_003458ac(*angle_x, &s0, &c0);
    r3_fn_003458ac(*angle_y, &s1, &c1);
    r3_fn_003458ac(*angle_z, &s2, &c2);
    s0c1 = r3_mul(s0, c1);
    s0s1 = r3_mul(s0, s1);
    y0 = gt_fpu_sub(r3_mul(c2, c1), r3_mul(s0s1, s2));
    y1 = gt_fpu_add(r3_mul(s2, c1), r3_mul(s0s1, c2));
    z1 = gt_fpu_sub(r3_mul(s2, s1), r3_mul(s0c1, c2));
    z0 = gt_fpu_add(r3_mul(c2, s1), r3_mul(s0c1, s2));
    y_axis->x_00 = y0;
    y_axis->z_08 = r3_mul(gt_fpu_neg(c0), s1);
    y_axis->y_04 = y1;
    x_axis->x_00 = r3_mul(gt_fpu_neg(s2), c0);
    x_axis->y_04 = r3_mul(c2, c0);
    x_axis->z_08 = s0;
    z_axis->z_08 = r3_mul(c0, c1);
    z_axis->x_00 = z0;
    z_axis->y_04 = z1;
}
