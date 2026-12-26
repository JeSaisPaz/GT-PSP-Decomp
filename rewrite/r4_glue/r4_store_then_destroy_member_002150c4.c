/* GT PSP EBOOT 0x002150c4 - store_then_destroy_member wrapper. */
#include "r4_glue.h"

u32 r4_tgt_002579ec(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_00259638(void * a0, u32 a1, u32 a2, u32 a3);

u32 r4_store_then_destroy_member_002150c4(void * self, u32 a1, u32 a2, u32 a3)
{
    void *me = self;
    u32 result;
    GT_STORE_P(((R4GlueP0 *)(me))->f_0 , r4_data_004cc618);
    result = r4_tgt_002579ec((u8 *)(me) + 0x00000014u, a1, a2, a3);
    (void)result;
    return r4_tgt_00259638(me, a1, a2, a3);
}
