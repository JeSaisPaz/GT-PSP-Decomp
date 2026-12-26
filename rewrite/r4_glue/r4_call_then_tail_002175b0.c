/* GT PSP EBOOT 0x002175b0 - call_then_tail wrapper. */
#include "r4_glue.h"

u32 r4_tgt_002174c4(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00272ab4(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_call_then_tail_002175b0(void * self, void * arg, u32 a2, u32 a3)
{
    void *me = self;
    u32 result = r4_tgt_00272ab4(me, r4_data_004f2ed8, a2, a3);
    (void)result;
    return r4_tgt_002174c4(me, arg, a2, a3);
}
