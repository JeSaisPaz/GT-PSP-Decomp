/* GT PSP EBOOT 0x00251d40 - store_vtable_after_call wrapper. */
#include "r4_glue.h"

u32 r4_tgt_0026e5a0(void * a0, u32 a1, u32 a2, u32 a3);

void * r4_store_vtable_after_call_00251d40(void * self, u32 a1, u32 a2, u32 a3)
{
    void *me = self;
    (void)r4_tgt_0026e5a0(me, a1, a2, a3);
    GT_STORE_P(((R4GlueP0 *)(me))->f_0 , r4_data_004ce0c0);
    return r4_data_004ce0c0;
}
