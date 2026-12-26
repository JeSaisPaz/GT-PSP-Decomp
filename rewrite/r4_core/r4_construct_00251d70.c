/* GT PSP EBOOT 0x00251d70 - base ctor 0x0026e5a0, then vtable 0x004ce0c0. */
#include "r4_core.h"

u32 r4_tgt_0026e5a0(void *a0, u32 a1, u32 a2, u32 a3);

void *r4_construct_00251d70(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    void *table = r4_data_004ce0c0;
    (void)r4_tgt_0026e5a0(self, a1, a2, a3);
    GT_STORE_P(obj->vtable , table);
    return table;
}
