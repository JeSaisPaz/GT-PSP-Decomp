/* GT PSP EBOOT 0x001fbc3c - call_then_tail wrapper. */
#include "r4_glue.h"

u32 r4_tgt_001fb4a0(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_0020bd20(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_call_then_tail_001fbc3c(void * self, void * other, u32 a2, u32 a3)
{
    void *me = self;
    (void)r4_tgt_0020bd20(me, r4_data_004f2ed8, a2, a3);
    return r4_tgt_001fb4a0(me, other, a2, a3);
}
