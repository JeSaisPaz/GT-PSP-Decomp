/* GT PSP EBOOT 0x001d2684 - store vtable 0x004cb440, tail call 0x00179548. */
#include "r4_core.h"

void r4_tgt_00179548(void *self, u32 a1, u32 a2, u32 a3);

void r4_store_jump_001d2684(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    GT_STORE_P(obj->vtable , r4_data_004cb440);
    r4_tgt_00179548(self, a1, a2, a3);
    return;
}
