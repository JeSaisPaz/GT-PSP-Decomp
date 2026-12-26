/* GT PSP EBOOT 0x001f4a68 - singleton_forward wrapper. */
#include "r4_glue.h"

void r4_tgt_001f48a0(u32 a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_004087a0(void * a0, void * a1, u32 a2, u32 a3);

void r4_singleton_forward_001f4a68(void * a0, void * a1, u32 a2, u32 a3)
{
    u32 object = r4_tgt_004087a0(a0, a1, a2, a3);
    r4_tgt_001f48a0(object, a1, a2, a3);
    return;
}
