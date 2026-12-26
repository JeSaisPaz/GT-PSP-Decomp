/* GT PSP EBOOT 0x001d80ec - singleton_forward wrapper. */
#include "r4_glue.h"

void r4_tgt_001d7fc8(u32 a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00403064(void * a0, void * a1, u32 a2, u32 a3);

void r4_singleton_forward_001d80ec(void * a0, void * a1, u32 a2, u32 a3)
{
    u32 object = r4_tgt_00403064(a0, a1, a2, a3);
    r4_tgt_001d7fc8(object, a1, a2, a3);
    return;
}
