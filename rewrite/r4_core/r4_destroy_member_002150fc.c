/* GT PSP EBOOT 0x002150fc - reset vtable 0x004cc618, member dtor at +20, tail 0x00259638. */
#include "r4_core.h"

u32 r4_tgt_002579ec(void *a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_00259638(void *a0, u32 a1, u32 a2, u32 a3);

u32 r4_destroy_member_002150fc(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    GT_STORE_P(obj->vtable , r4_data_004cc618);
    (void)r4_tgt_002579ec((u8 *)self + 0x00000014, a1, a2, a3);
    return r4_tgt_00259638(self, a1, a2, a3);
}
