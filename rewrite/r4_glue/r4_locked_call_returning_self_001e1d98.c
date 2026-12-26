/* GT PSP EBOOT 0x001e1d98 - locked_call_returning_self wrapper. */
#include "r4_glue.h"

u32 r4_tgt_00165178(void * a0, u32 a1, u32 a2, u32 a3);
void r4_tgt_003304e0(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_0033057c(void * a0, u32 a1, u32 a2, u32 a3);

void * r4_locked_call_returning_self_001e1d98(void * self, u32 a1, u32 a2, u32 a3)
{
    void *me = self;
    (void)r4_tgt_003304e0(r4_data_004f175c, a1, a2, a3);
    (void)r4_tgt_00165178(me, a1 + 0x0000015cu, a2, a3);
    (void)r4_tgt_0033057c(r4_data_004f175c, a1, a2, a3);
    return me;
}
