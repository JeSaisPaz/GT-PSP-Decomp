/* GT PSP EBOOT 0x0020d780 - base ctor 0x00161984, then vtable 0x004c2aa0. */
#include "r4_core.h"

void r4_tgt_00161984(void *a0, u32 a1, u32 a2, u32 a3);

void *r4_construct_0020d780(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    void *table = r4_data_004c2aa0;
    (void)r4_tgt_00161984(self, a1, a2, a3);
    GT_STORE_P(obj->vtable , table);
    return table;
}
