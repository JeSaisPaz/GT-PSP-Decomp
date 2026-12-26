/* GT PSP EBOOT 0x001f1f6c - base ctor 0x00161984, then vtable 0x004c4028. */
#include "r4_core.h"

void r4_tgt_00161984(void *a0, u32 a1, u32 a2, u32 a3);

void *r4_construct_001f1f6c(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    void *table = r4_data_004c4028;
    (void)r4_tgt_00161984(self, a1, a2, a3);
    GT_STORE_P(obj->vtable , table);
    return table;
}
