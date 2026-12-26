/* GT PSP EBOOT 0x001d3d98 - singleton_forward wrapper. */
#include "r4_glue.h"

void r4_tgt_001d3be0(u32 a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_004004bc(void * a0, void * a1, u32 a2, u32 a3);

void r4_singleton_forward_001d3d98(void * a0, void * a1, u32 a2, u32 a3)
{
    u32 object = r4_tgt_004004bc(a0, a1, a2, a3);
    r4_tgt_001d3be0(object, a1, a2, a3);
    return;
}
