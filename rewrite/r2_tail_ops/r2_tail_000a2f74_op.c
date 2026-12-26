/* GT PSP EBOOT 0x000a2f74 - true tail call to 0x000a2dec. */
#include "r2_tail_ops.h"

u32 r2_tail_000a2f74_op(GenTailObj_000a2f74 *value, u32 value2)
{
    (void)value;
    (void)value2;
    return r2_tailcallee_000a2f74_000a2dec(value->f_0, gt_ptr_from_u32(value2));
}
