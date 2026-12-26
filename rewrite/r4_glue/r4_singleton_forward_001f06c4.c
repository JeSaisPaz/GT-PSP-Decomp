/* GT PSP EBOOT 0x001f06c4 - singleton_forward wrapper. */
#include "r4_glue.h"

void r4_tgt_001f050c(u32 a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00407478(void * a0, void * a1, u32 a2, u32 a3);

void r4_singleton_forward_001f06c4(void * a0, void * a1, u32 a2, u32 a3)
{
    u32 object = r4_tgt_00407478(a0, a1, a2, a3);
    r4_tgt_001f050c(object, a1, a2, a3);
    return;
}
