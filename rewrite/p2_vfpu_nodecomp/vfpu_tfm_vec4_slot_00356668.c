/* GT PSP EBOOT 0x00356668 - Transform 4D vector by matrix stack slot (VFPU) */
#include "p2_vfpu_nodecomp.h"

void vfpu_tfm_vec4_slot_00356668(u32 slot, float *out, const float *vec, u32 transpose, u32 flag)
{
    const float *m = FUN_00352fac(gen_arru8_005690e0, slot, (flag & 0xffu) != 0u ? 1u : 0u);
    gt_vfpu_tfm4(out, m, vec, (transpose & 0xffu) != 0u);
}
