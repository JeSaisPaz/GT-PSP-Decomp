/* GT PSP EBOOT 0x001fa238 - construct_then_forward wrapper. */
#include "r4_glue.h"

u32 r4_tgt_001fa18c(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_001fb120(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_construct_then_forward_001fa238(void * self, void * arg, u32 a2, u32 a3)
{
    void *me = self;
    (void)r4_tgt_001fb120(me, r4_data_004f2ed8, a2, a3);
    return r4_tgt_001fa18c(me, arg, a2, a3);
}
