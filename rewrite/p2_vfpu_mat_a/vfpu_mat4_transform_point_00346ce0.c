/* GT PSP EBOOT 0x00346ce0 - Transform 3D point (w=1) by 4x4 matrix (VFPU vhtfm4) */
#include "p2_vfpu_mat_a.h"

void vfpu_mat4_transform_point_00346ce0(float *out, const GtMat4 *m, const float *p)
{
    float res[4];
    gt_vfpu_mat4_transform_point(res, m, p[0], p[1], p[2]);
    out[0] = res[0];
    out[1] = res[1];
    out[2] = res[2];
}
