/* GT PSP EBOOT 0x00217390 - forward_field wrapper. */
#include "r4_glue.h"

u32 r4_tgt_002c6fd4(void * a0, u32 a1, u32 a2, u32 a3);

u32 r4_forward_field_00217390(void * self, u32 a1, u32 a2, u32 a3)
{
    (void)a1;
    u32 member = ((R4GlueW8 *)(self))->f_8;
    return r4_tgt_002c6fd4(self, member, a2, a3);
}
