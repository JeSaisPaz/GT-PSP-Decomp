/* GT PSP EBOOT 0x002169a0 - reset vtable 0x004cc698, member dtor at +104, tail 0x002cbfc4. */
#include "r4_core.h"

u32 r4_tgt_00324dc4(void *a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_002cbfc4(void *a0, u32 a1, u32 a2, u32 a3);

u32 r4_destroy_member_002169a0(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    GT_STORE_P(obj->vtable , r4_data_004cc698);
    (void)r4_tgt_00324dc4((u8 *)self + 0x00000068, a1, a2, a3);
    return r4_tgt_002cbfc4(self, a1, a2, a3);
}
