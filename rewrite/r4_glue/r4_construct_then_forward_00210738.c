/* GT PSP EBOOT 0x00210738 - construct_then_forward wrapper. */
#include "r4_glue.h"

u32 r4_tgt_00210564(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00226218(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_construct_then_forward_00210738(void * self, void * arg, u32 a2, u32 a3)
{
    void *me = self;
    (void)r4_tgt_00226218(me, r4_data_004f2ed8, a2, a3);
    return r4_tgt_00210564(me, arg, a2, a3);
}
