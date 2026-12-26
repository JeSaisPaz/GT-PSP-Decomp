/* GT PSP EBOOT 0x000ca71c - true tail call to 0x000d6168. */
#include "r2_rem_ops.h"

u32 r2_rem_000ca71c_op(GenTailObj_000ca71c *value)
{
    (void)value;
    return r2_tailcallee_000ca71c_000d6168(value->f_4);
}
