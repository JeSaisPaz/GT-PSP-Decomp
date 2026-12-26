/* GT PSP EBOOT 0x001d755c - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

void r4_tgt_001670e4(void *value, u32 value2);
u32 r4_tgt_001d7454(u32 a0, u32 a1, void * a2, void * a3);

u32 r4_wrapper_001d755c(u32 a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_001670e4(gt_ptr_from_u32(a0), gt_u32_from_ptr(a1));
    return r4_tgt_001d7454(a0, 1, a2, a3);
}
