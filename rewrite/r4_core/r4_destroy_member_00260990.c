/* GT PSP EBOOT 0x00260990 - reset vtable 0x004cea20, member dtor at +12, tail 0x00260554. */
#include "r4_core.h"

u32 r4_tgt_002579ec(void *a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_00260554(void *a0, u32 a1, u32 a2, u32 a3);

u32 r4_destroy_member_00260990(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    GT_STORE_P(obj->vtable , r4_data_004cea20);
    (void)r4_tgt_002579ec((u8 *)self + 0x0000000c, a1, a2, a3);
    return r4_tgt_00260554(self, a1, a2, a3);
}
