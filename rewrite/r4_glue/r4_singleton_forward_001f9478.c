/* GT PSP EBOOT 0x001f9478 - singleton_forward wrapper. */
#include "r4_glue.h"

void r4_tgt_001f92c0(u32 a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_0040acfc(void * a0, void * a1, u32 a2, u32 a3);

void r4_singleton_forward_001f9478(void * a0, void * a1, u32 a2, u32 a3)
{
    u32 object = r4_tgt_0040acfc(a0, a1, a2, a3);
    r4_tgt_001f92c0(object, a1, a2, a3);
    return;
}
