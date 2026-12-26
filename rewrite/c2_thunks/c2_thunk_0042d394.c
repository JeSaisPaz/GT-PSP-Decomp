/* GT PSP EBOOT 0x0042d394 - jump thunk to 0x0029de6c. */
#include "c2_thunks.h"
#include "../include/gt_fpu.h"

u32 c2_thunk_0042d394(float p0_f, u32 p1)
{
    return c2_thunk_target_0029de6c(p0_f, gt_ptr_from_u32(p1));
}
