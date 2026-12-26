/* GT PSP EBOOT 0x000c1824 - true tail call to 0x000c15fc. */
#include "r2_rem_ops.h"

u32 r2_rem_000c1824_op(GenTailObj_000c1824 *value, u32 value2)
{
    (void)value;
    (void)value2;
    return gt_fpu_bits(r2_tailcallee_000c1824_000c15fc((u32)(value->f_4), (u32)(value2)));
}
