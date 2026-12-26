/* GT PSP EBOOT 0x001f1f3c - store_vtable_after_call wrapper. */
#include "r4_glue.h"

void r4_tgt_00161984(void * a0, u32 a1, u32 a2, u32 a3);

void * r4_store_vtable_after_call_001f1f3c(void * self, u32 a1, u32 a2, u32 a3)
{
    void *me = self;
    (void)r4_tgt_00161984(me, a1, a2, a3);
    GT_STORE_P(((R4GlueP0 *)(me))->f_0 , r4_data_004c4028);
    return r4_data_004c4028;
}
