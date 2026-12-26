/* GT PSP EBOOT 0x0020bb58 - locked_call_returning_self wrapper. */
#include "r4_glue.h"

u32 r4_tgt_00272abc(void * a0, u32 a1, u32 a2, u32 a3);
void r4_tgt_003304e0(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_0033057c(void * a0, u32 a1, u32 a2, u32 a3);

void * r4_locked_call_returning_self_0020bb58(void * self, u32 a1, u32 a2, u32 a3)
{
    void *me = self;
    (void)r4_tgt_003304e0(r4_data_004f21b0, a1, a2, a3);
    (void)r4_tgt_00272abc(me, a1 + 0x0000006cu, a2, a3);
    (void)r4_tgt_0033057c(r4_data_004f21b0, a1, a2, a3);
    return me;
}
