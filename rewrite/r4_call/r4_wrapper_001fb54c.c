/* GT PSP EBOOT 0x001fb54c - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

u32 r4_tgt_001b4ba0(u32 a0, void * a1, void * a2, void * a3);
void r4_tgt_001b9168(void *value);

u32 r4_wrapper_001fb54c(u32 a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_001b9168(gt_ptr_from_u32(a0));
    return r4_tgt_001b4ba0(a0 + 0x78, a1, a2, a3);
}
