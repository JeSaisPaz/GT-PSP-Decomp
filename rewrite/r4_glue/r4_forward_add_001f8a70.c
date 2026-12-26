/* GT PSP EBOOT 0x001f8a70 - forward_add wrapper. */
#include "r4_glue.h"

u32 r4_tgt_003815e0(void * a0, u32 a1, u32 a2, u32 a3);

u32 r4_forward_add_001f8a70(void * self, u32 a1, u32 a2, u32 a3)
{
    return r4_tgt_003815e0((u8 *)self + 0x00000064u, a1, a2, a3);
}
