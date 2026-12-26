/* GT PSP EBOOT 0x003527b0 - Copy active 4x4 matrix from stack object (VFPU) */
#include "p2_vfpu_nodecomp.h"

void vfpu_copy_active_mat4_003527b0(const void *self, void *dst)
{
    const u8 *base = (const u8 *)self;
    u32 index;
    GT_PTR32(const void) src;
    __builtin_memcpy(&index, base + 0xd10, 4);
    __builtin_memcpy(&src, base + 0xd00 + index * sizeof(src), sizeof(src));
    gt_vfpu_copy_mat4(dst, GT_LOAD_P(const void, src), 0);
}
