/* GT PSP EBOOT 0x00260bf8 - reset_member wrapper. */
#include "r4_glue.h"

void r4_tgt_00265d68(void * a0, u32 a1, u32 a2, u32 a3);

void * r4_reset_member_00260bf8(void * self, u32 a1, u32 a2, u32 a3)
{
    void *me = self;
    GT_STORE_P(((R4GlueP0 *)(me))->f_0 , r4_data_004ce868);
    (void)r4_tgt_00265d68((u8 *)me + 0x00000008u, a1, a2, a3);
    GT_STORE_P(((R4GlueP0 *)(me))->f_0 , r4_data_004cf638);
    return r4_data_004cf638;
}
