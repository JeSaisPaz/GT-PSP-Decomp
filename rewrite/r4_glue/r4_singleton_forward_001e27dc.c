/* GT PSP EBOOT 0x001e27dc - singleton_forward wrapper. */
#include "r4_glue.h"

void r4_tgt_001e2624(u32 a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_004058cc(void * a0, void * a1, u32 a2, u32 a3);

void r4_singleton_forward_001e27dc(void * a0, void * a1, u32 a2, u32 a3)
{
    u32 object = r4_tgt_004058cc(a0, a1, a2, a3);
    r4_tgt_001e2624(object, a1, a2, a3);
    return;
}
