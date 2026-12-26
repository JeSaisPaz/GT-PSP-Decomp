/* GT PSP EBOOT 0x0020e868 - reset vtable 0x004cc3e0, member dtor at +0, tail 0x001e0c98. */
#include "r4_core.h"

void r4_tgt_0020e56c(void *a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_001e0c98(void *a0, u32 a1, u32 a2, u32 a3);

u32 r4_destroy_0020e868(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    GT_STORE_P(obj->vtable , r4_data_004cc3e0);
    (void)r4_tgt_0020e56c(self, a1, a2, a3);
    return r4_tgt_001e0c98(self, a1, a2, a3);
}
