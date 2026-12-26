/* GT PSP EBOOT 0x001e8f70 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_00384f44(void *object, void *object2);

u32 r4_wrapper_001e8f70(u32 a0, u32 a1, u32 a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_00384f44(gt_ptr_from_u32(a0), gt_ptr_from_u32(a2));
    return a0;
}
