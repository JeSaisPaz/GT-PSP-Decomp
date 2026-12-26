/* GT PSP EBOOT 0x003565e0 - Transform 3D direction (w=0) by matrix stack slot (VFPU) */
#include "p2_vfpu_nodecomp.h"

void vfpu_tfm_dir3_003565e0(u32 slot, float *out, const float *dir, u32 plain, u32 flag)
{
    const float *m = FUN_00352fac(gen_arru8_005690e0, slot, (flag & 0xffu) != 0u ? 1u : 0u);
    float v[4];
    v[0] = dir[0];
    v[1] = dir[1];
    v[2] = dir[2];
    v[3] = 0.0f;
    gt_vfpu_tfm4(out, m, v, (plain & 0xffu) != 0u);
}
