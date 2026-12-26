/* GT PSP EBOOT 0x0034a648 - Set 4x4 matrix to identity (VFPU vmidt) */
#include "p2_vfpu_mat_a.h"

void vfpu_mat4_identity_0034a648(GtMat4 *m)
{
    gt_vfpu_mat4_identity(m);
}
