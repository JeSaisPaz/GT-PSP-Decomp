/* GT PSP EBOOT 0x00204e08 - allocate 0x1b0/0x4, construct, then holder init. */
#include "r4_core.h"

u32 r4_tgt_00257c20(u32 a0, u32 a1, u32 a2, u32 a3);
void r4_tail1_00204d14(u32 object);
u32 r4_tail2_00165190(void *out, void *slot);

u32 r4_make_00204e08(void *out, u32 a1, u32 a2, u32 a3)
{
    u32 object;
    __attribute__((aligned(16))) u32 slot;
    volatile u8 frame_pad[8];
    __attribute__((aligned(16))) volatile u8 align_pad[16];

    align_pad[0] = 0;
    slot = align_pad[0];
    (void)a1;
    frame_pad[0] = 0;
    (void)frame_pad[0];
    object = r4_tgt_00257c20(0x000001b0u, 0x00000004u, a2, a3);
    r4_tail1_00204d14(object);
    slot = object;
    return r4_tail2_00165190(out, &slot);
}
