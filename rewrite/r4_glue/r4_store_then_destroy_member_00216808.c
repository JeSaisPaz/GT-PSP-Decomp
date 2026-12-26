/* GT PSP EBOOT 0x00216808 - store_then_destroy_member wrapper. */
#include "r4_glue.h"

u32 r4_tgt_002579ec(void * a0, u32 a1, u32 a2, u32 a3);
void r4_tgt_00257b5c(void * a0, u32 a1, u32 a2, u32 a3);

void r4_store_then_destroy_member_00216808(void * self, u32 a1, u32 a2, u32 a3)
{
    void *me = self;
    u32 result;
    GT_STORE_P(((R4GlueP0 *)(me))->f_0 , r4_data_004cc678);
    result = r4_tgt_002579ec((u8 *)(me) + 0x0000000cu, a1, a2, a3);
    (void)result;
    r4_tgt_00257b5c(me, a1, a2, a3);
    return;
}
