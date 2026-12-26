/* GT PSP EBOOT 0x001e9758 - construct_then_forward wrapper. */
#include "r4_glue.h"

u32 r4_tgt_001e964c(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_001fa8d8(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_construct_then_forward_001e9758(void * self, void * arg, u32 a2, u32 a3)
{
    void *me = self;
    (void)r4_tgt_001fa8d8(me, r4_data_004f2ed8, a2, a3);
    return r4_tgt_001e964c(me, arg, a2, a3);
}
