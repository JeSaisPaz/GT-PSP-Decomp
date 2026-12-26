/* GT PSP EBOOT 0x001f4b0c - singleton_forward wrapper. */
#include "r4_glue.h"

void r4_tgt_001f477c(u32 a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00408820(void * a0, void * a1, u32 a2, u32 a3);

void r4_singleton_forward_001f4b0c(void * a0, void * a1, u32 a2, u32 a3)
{
    u32 object = r4_tgt_00408820(a0, a1, a2, a3);
    r4_tgt_001f477c(object, a1, a2, a3);
    return;
}
