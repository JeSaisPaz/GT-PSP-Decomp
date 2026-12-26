/* GT PSP EBOOT 0x0034a994 - Multiply two 4x4 matrices (VFPU vmmul) */
#include "p2_vfpu_mat_a.h"

void vfpu_mat4_mul_0034a994(GtMat4 *out, const GtMat4 *a, const GtMat4 *b)
{
    gt_vfpu_mat4_mul_m200_m000(out, a, b);
}
