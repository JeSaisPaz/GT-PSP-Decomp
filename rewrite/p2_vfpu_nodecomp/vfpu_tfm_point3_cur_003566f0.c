/* GT PSP EBOOT 0x003566f0 - Transform 3D point (w=1) by current GU matrix (VFPU) */
#include "p2_vfpu_nodecomp.h"

void vfpu_tfm_point3_cur_003566f0(float *out, const float *point)
{
    const float *m = FUN_00352ec0(gen_arru8_005690e0, gen_data_00569df0);
    float v[4];
    v[0] = point[0];
    v[1] = point[1];
    v[2] = point[2];
    v[3] = 1.0f;
    gt_vfpu_tfm4(out, m, v, 0);
}
