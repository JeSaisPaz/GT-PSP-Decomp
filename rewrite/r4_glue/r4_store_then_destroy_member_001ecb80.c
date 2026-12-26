/* GT PSP EBOOT 0x001ecb80 - store_then_destroy_member wrapper. */
#include "r4_glue.h"

void r4_tgt_00257b5c(void * a0, u32 a1, u32 a2, u32 a3);
void r4_tgt_003070fc(void * a0, u32 a1, u32 a2, u32 a3);

void r4_store_then_destroy_member_001ecb80(void * self, u32 a1, u32 a2, u32 a3)
{
    void *me = self;
    GT_STORE_P(((R4GlueP0 *)(me))->f_0 , r4_data_004cba50);
    r4_tgt_003070fc((u8 *)(me) + 0x0000000cu, a1, a2, a3);
    r4_tgt_00257b5c(me, a1, a2, a3);
    return;
}
