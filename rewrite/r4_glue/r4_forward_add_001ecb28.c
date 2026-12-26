/* GT PSP EBOOT 0x001ecb28 - forward_add wrapper. */
#include "r4_glue.h"

u32 r4_tgt_0030787c(void * a0, u32 a1, u32 a2, u32 a3);

u32 r4_forward_add_001ecb28(void * self, u32 a1, u32 a2, u32 a3)
{
    return r4_tgt_0030787c((u8 *)self + 0x0000000cu, a1, a2, a3);
}
