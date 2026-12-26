/* GT PSP EBOOT 0x00209810 - construct_then_forward wrapper. */
#include "r4_glue.h"

u32 r4_tgt_001fd3d0(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00209724(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_construct_then_forward_00209810(void * self, void * arg, u32 a2, u32 a3)
{
    void *me = self;
    (void)r4_tgt_001fd3d0(me, r4_data_004f2ed8, a2, a3);
    return r4_tgt_00209724(me, arg, a2, a3);
}
