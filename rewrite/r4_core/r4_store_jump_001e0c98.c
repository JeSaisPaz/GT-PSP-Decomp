/* GT PSP EBOOT 0x001e0c98 - store vtable 0x004cb8b0, tail call 0x001fa3f4. */
#include "r4_core.h"

u32 r4_tgt_001fa3f4(void *self, u32 a1, u32 a2, u32 a3);

u32 r4_store_jump_001e0c98(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    GT_STORE_P(obj->vtable , r4_data_004cb8b0);
    return r4_tgt_001fa3f4(self, a1, a2, a3);
}
