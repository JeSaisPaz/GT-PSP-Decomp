/* GT PSP EBOOT 0x000a3308 - true tail call to 0x000a31a4. */
#include "r2_tail_ops.h"

u32 r2_tail_000a3308_op(GenTailObj_000a3308 *value, u32 value2)
{
    (void)value;
    (void)value2;
    return r2_tailcallee_000a3308_000a31a4(value->f_0, gt_ptr_from_u32(value2));
}
