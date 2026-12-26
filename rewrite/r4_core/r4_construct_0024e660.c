/* GT PSP EBOOT 0x0024e660 - base ctor 0x0027a88c, then vtable 0x004b3440. */
#include "r4_core.h"

void r4_tgt_0027a88c(void *a0, u32 a1, u32 a2, u32 a3);

void *r4_construct_0024e660(void *self, u32 a1, u32 a2, u32 a3)
{
    R4VtableObject *obj = self;
    void *table = r4_data_004b3440;
    (void)r4_tgt_0027a88c(self, a1, a2, a3);
    GT_STORE_P(obj->vtable , table);
    return table;
}
