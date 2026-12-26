/* GT PSP EBOOT 0x00256174 - call_then_tail_pair wrapper. */
#include "r4_glue.h"

u32 r4_tgt_0024eab0(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_002560c8(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_call_then_tail_pair_00256174(void * self, void * arg, u32 a2, u32 a3)
{
    void *me = self;
    u32 result = r4_tgt_0024eab0(me, r4_data_004f2ed8, a2, a3);
    (void)result;
    return r4_tgt_002560c8(me, arg, a2, a3);
}
