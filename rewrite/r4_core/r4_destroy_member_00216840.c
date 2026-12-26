/* GT PSP EBOOT 0x00216840 - reset vtable 0x004cc678, member dtor at +12, tail 0x00257b5c. */
#include "r4_core.h"

u32 r4_tgt_002579ec(void *a0, u32 a1, u32 a2, u32 a3);
void r4_tgt_00257b5c(void *a0, u32 a1, u32 a2, u32 a3);

void r4_destroy_member_00216840(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    GT_STORE_P(obj->vtable , r4_data_004cc678);
    (void)r4_tgt_002579ec((u8 *)self + 0x0000000c, a1, a2, a3);
    r4_tgt_00257b5c(self, a1, a2, a3);
    return;
}
