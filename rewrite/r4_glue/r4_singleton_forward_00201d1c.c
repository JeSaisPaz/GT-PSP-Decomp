/* GT PSP EBOOT 0x00201d1c - singleton_forward wrapper. */
#include "r4_glue.h"

void r4_tgt_0020198c(u32 a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_0040ce60(void * a0, void * a1, u32 a2, u32 a3);

void r4_singleton_forward_00201d1c(void * a0, void * a1, u32 a2, u32 a3)
{
    u32 object = r4_tgt_0040ce60(a0, a1, a2, a3);
    r4_tgt_0020198c(object, a1, a2, a3);
    return;
}
