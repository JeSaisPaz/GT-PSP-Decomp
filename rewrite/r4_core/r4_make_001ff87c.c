/* GT PSP EBOOT 0x001ff87c - allocate 0x120/0x4, construct, then holder init. */
#include "r4_core.h"

u32 r4_tgt_00257c20(u32 a0, u32 a1, u32 a2, u32 a3);
void r4_tail1_001ff5dc(u32 object);
u32 r4_tail2_001fd3d0(void *out, void *slot);

u32 r4_make_001ff87c(void *out, u32 a1, u32 a2, u32 a3)
{
    u32 object;
    u32 slot;
    volatile u8 frame_pad[8];
    (void)a1;
    frame_pad[0] = 0;
    (void)frame_pad[0];
    object = r4_tgt_00257c20(0x00000120u, 0x00000004u, a2, a3);
    r4_tail1_001ff5dc(object);
    slot = object;
    return r4_tail2_001fd3d0(out, &slot);
}
