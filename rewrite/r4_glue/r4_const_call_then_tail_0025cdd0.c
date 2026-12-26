/* GT PSP EBOOT 0x0025cdd0 - const_call_then_tail wrapper. */
#include "r4_glue.h"

u32 r4_tgt_0025cce4(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00272ab4(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_const_call_then_tail_0025cdd0(void * self, void * arg, u32 a2, u32 a3)
{
    void *me = self;
    void *ar = arg;
    (void)r4_tgt_00272ab4(me, r4_data_004f2ed8, a2, a3);
    return r4_tgt_0025cce4(me, ar, a2, a3);
}
