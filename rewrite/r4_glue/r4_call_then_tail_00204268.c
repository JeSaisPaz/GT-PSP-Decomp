/* GT PSP EBOOT 0x00204268 - call_then_tail wrapper. */
#include "r4_glue.h"

u32 r4_tgt_00165190(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_0020417c(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_call_then_tail_00204268(void * self, void * other, u32 a2, u32 a3)
{
    void *me = self;
    (void)r4_tgt_00165190(me, r4_data_004f2ed8, a2, a3);
    return r4_tgt_0020417c(me, other, a2, a3);
}
