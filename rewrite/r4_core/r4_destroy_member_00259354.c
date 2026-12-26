/* GT PSP EBOOT 0x00259354 - reset vtable 0x004c7870, member dtor at +20, tail 0x002740b0. */
#include "r4_core.h"

void r4_tgt_00265d68(void *a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_002740b0(void *a0, u32 a1, u32 a2, u32 a3);

u32 r4_destroy_member_00259354(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    GT_STORE_P(obj->vtable , r4_data_004c7870);
    (void)r4_tgt_00265d68((u8 *)self + 0x00000014, a1, a2, a3);
    return r4_tgt_002740b0(self, a1, a2, a3);
}
