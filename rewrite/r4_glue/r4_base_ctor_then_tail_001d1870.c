/* GT PSP EBOOT 0x001d1870 - base_ctor_then_tail wrapper. */
#include "r4_glue.h"

u32 r4_tgt_001d15e4(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_001d1e8c(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_base_ctor_then_tail_001d1870(void * self, void * name, u32 a2, u32 a3)
{
    void *me = self;
    u32 result = r4_tgt_001d1e8c(me, r4_data_004f2ed8, a2, a3);
    (void)result;
    return r4_tgt_001d15e4(me, name, a2, a3);
}
