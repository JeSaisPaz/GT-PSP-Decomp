/* GT PSP EBOOT 0x001f3098 - singleton_forward wrapper. */
#include "r4_glue.h"

void r4_tgt_001f2f74(u32 a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00408010(void * a0, void * a1, u32 a2, u32 a3);

void r4_singleton_forward_001f3098(void * a0, void * a1, u32 a2, u32 a3)
{
    u32 object = r4_tgt_00408010(a0, a1, a2, a3);
    r4_tgt_001f2f74(object, a1, a2, a3);
    return;
}
