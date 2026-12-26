/* GT PSP EBOOT 0x00346774 - 4x4 matrix * 4-vector transform (VFPU) */
#include "p2_vfpu_nodecomp.h"

void vfpu_mat4_mul_vec4_00346774(float *out, const float *m, const float *v)
{
    gt_vfpu_tfm4(out, m, v, 0);
}
