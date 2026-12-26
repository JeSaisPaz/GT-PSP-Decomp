/* GT PSP EBOOT 0x001ece60 - test_then_act wrapper. */
#include "r4_glue.h"

u32 r4_tgt_001ecc2c(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_00257ad8(void * a0, u32 a1, u32 a2, u32 a3);
u32 r4_tgt_00272f20(u32 a0, u32 a1, u32 a2, u32 a3);

u32 r4_test_then_act_001ece60(void * a0, void * a1, u32 a2, u32 a3)
{
    void *x0 = a0;
    void *x1 = a1;
    u32 s0 = ((R4GlueW0 *)(x1))->f_0;
    u32 x;
    if (s0 == 0u) return 0u;
    x = r4_tgt_001ecc2c(x0, x1, a2, a3);
    if (r4_tgt_00272f20(s0, x, a2, a3) == 0u) return 0u;
    (void)r4_tgt_00257ad8(x0, ((R4GlueW0 *)(x1))->f_0, a2, a3);
    return 1u;
}
