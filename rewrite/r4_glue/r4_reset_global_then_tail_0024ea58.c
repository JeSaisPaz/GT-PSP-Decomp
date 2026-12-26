/* GT PSP EBOOT 0x0024ea58 - reset_global_then_tail wrapper. */
#include "r4_glue.h"

u32 r4_tgt_0024e96c(void * a0, void * a1, u32 a2, u32 a3);
u32 r4_tgt_002780d8(void * a0, void * a1, u32 a2, u32 a3);

u32 r4_reset_global_then_tail_0024ea58(void * slot, void * object, u32 a2, u32 a3)
{
    void *s = slot;
    void *o = object;
    (void)r4_tgt_002780d8(s, r4_data_004f2ed8, a2, a3);
    return r4_tgt_0024e96c(s, o, a2, a3);
}
