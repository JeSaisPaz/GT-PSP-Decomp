/* GT PSP EBOOT 0x003526f8 - Fetch and copy/transpose 4x4 matrix from stack slot (VFPU) */
#include "p2_vfpu_nodecomp.h"

void vfpu_copy_mat4_slot_003526f8(void *self, void *out, u32 transpose, u32 flag, u32 slot)
{
    const float *m = FUN_00352fac(self, slot, flag & 0xffu);
    gt_vfpu_copy_mat4(out, m, (transpose & 0xffu) != 0u);
}
