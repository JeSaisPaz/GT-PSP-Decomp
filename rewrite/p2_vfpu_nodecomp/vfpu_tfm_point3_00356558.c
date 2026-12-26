/* GT PSP EBOOT 0x00356558 - Transform 3D point (w=1) by matrix stack slot (VFPU) */
#include "p2_vfpu_nodecomp.h"

void vfpu_tfm_point3_00356558(u32 slot, float *out, const float *point, u32 plain, u32 flag)
{
    const float *m = FUN_00352fac(gen_arru8_005690e0, slot, (flag & 0xffu) != 0u ? 1u : 0u);
    float v[4];
    v[0] = point[0];
    v[1] = point[1];
    v[2] = point[2];
    v[3] = 1.0f;
    gt_vfpu_tfm4(out, m, v, (plain & 0xffu) != 0u);
}
