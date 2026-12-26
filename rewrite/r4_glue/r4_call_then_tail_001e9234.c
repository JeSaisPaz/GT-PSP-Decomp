/* GT PSP EBOOT 0x001e9234 - call_then_tail wrapper. */
#include "r4_glue.h"

u32 r4_tgt_0018fbf4(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_001e9128(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_call_then_tail_001e9234(void * self, void * other, u32 a2, u32 a3)
{
    void *me = self;
    (void)r4_tgt_0018fbf4(me, r4_data_004f2ed8, a2, a3);
    return r4_tgt_001e9128(me, other, a2, a3);
}
