/* GT PSP EBOOT 0x002082f8 - construct_then_forward wrapper. */
#include "r4_glue.h"

u32 r4_tgt_002081ec(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00208b9c(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_construct_then_forward_002082f8(void * self, void * arg, u32 a2, u32 a3)
{
    void *me = self;
    (void)r4_tgt_00208b9c(me, r4_data_004f2ed8, a2, a3);
    return r4_tgt_002081ec(me, arg, a2, a3);
}
