/* GT PSP EBOOT 0x001e97e8 - allocate 0x140/0x4, construct, then holder init. */
#include "r4_core.h"

u32 r4_tgt_00257c20(u32 a0, u32 a1, u32 a2, u32 a3);
void r4_tail1_001e9544(u32 object);
u32 r4_tail2_001fa8d8(void *out, void *slot);

u32 r4_make_001e97e8(void *out, u32 a1, u32 a2, u32 a3)
{
    u32 object;
    u32 slot;
    volatile u8 frame_pad[8];
    (void)a1;
    frame_pad[0] = 0;
    (void)frame_pad[0];
    object = r4_tgt_00257c20(0x00000140u, 0x00000004u, a2, a3);
    r4_tail1_001e9544(object);
    slot = object;
    return r4_tail2_001fa8d8(out, &slot);
}
