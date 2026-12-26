/* GT PSP EBOOT 0x002557e8 - const_call_then_tail wrapper. */
#include "r4_glue.h"

u32 r4_tgt_0024eab0(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_0025573c(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_const_call_then_tail_002557e8(void * self, void * arg, u32 a2, u32 a3)
{
    void *me = self;
    void *ar = arg;
    (void)r4_tgt_0024eab0(me, r4_data_004f2ed8, a2, a3);
    return r4_tgt_0025573c(me, ar, a2, a3);
}
