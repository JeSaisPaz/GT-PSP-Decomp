/* GT PSP EBOOT 0x001f1d9c - call_then_tail wrapper. */
#include "r4_glue.h"

u32 r4_tgt_001f1bc8(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_001fb120(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_call_then_tail_001f1d9c(void * self, void * arg, u32 a2, u32 a3)
{
    void *me = self;
    u32 result = r4_tgt_001fb120(me, r4_data_004f2ed8, a2, a3);
    (void)result;
    return r4_tgt_001f1bc8(me, arg, a2, a3);
}
