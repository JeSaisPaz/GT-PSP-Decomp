/* GT PSP EBOOT 0x001e0db4 - offset_call wrapper. */
#include "r4_glue.h"

u32 r4_tgt_00272abc(void * a0, u32 a1, u32 a2, u32 a3);

void * r4_offset_call_001e0db4(void * self, u32 a1, u32 a2, u32 a3)
{
    void *me = self;
    (void)r4_tgt_00272abc(me, a1 + 0x0000018cu, a2, a3);
    return me;
}
