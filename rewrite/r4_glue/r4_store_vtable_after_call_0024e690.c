/* GT PSP EBOOT 0x0024e690 - store_vtable_after_call wrapper. */
#include "r4_glue.h"

void r4_tgt_0027a88c(void * a0, u32 a1, u32 a2, u32 a3);

void * r4_store_vtable_after_call_0024e690(void * self, u32 a1, u32 a2, u32 a3)
{
    void *me = self;
    (void)r4_tgt_0027a88c(me, a1, a2, a3);
    GT_STORE_P(((R4GlueP0 *)(me))->f_0 , r4_data_004b3440);
    return r4_data_004b3440;
}
