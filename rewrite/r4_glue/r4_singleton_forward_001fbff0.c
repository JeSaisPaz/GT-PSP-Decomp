/* GT PSP EBOOT 0x001fbff0 - singleton_forward wrapper. */
#include "r4_glue.h"

void r4_tgt_001fbe38(u32 a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_0040b084(void * a0, void * a1, u32 a2, u32 a3);

void r4_singleton_forward_001fbff0(void * a0, void * a1, u32 a2, u32 a3)
{
    u32 object = r4_tgt_0040b084(a0, a1, a2, a3);
    r4_tgt_001fbe38(object, a1, a2, a3);
    return;
}
