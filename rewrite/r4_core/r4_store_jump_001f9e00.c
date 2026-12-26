/* GT PSP EBOOT 0x001f9e00 - store vtable 0x004b4d28, tail call 0x002740b0. */
#include "r4_core.h"

u32 r4_tgt_002740b0(void *self, u32 a1, u32 a2, u32 a3);

u32 r4_store_jump_001f9e00(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    GT_STORE_P(obj->vtable , r4_data_004b4d28);
    return r4_tgt_002740b0(self, a1, a2, a3);
}
