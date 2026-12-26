/* GT PSP EBOOT 0x000ca72c - true tail call to 0x000d7758. */
#include "r2_rem_ops.h"

u32 r2_rem_000ca72c_op(GenTailObj_000ca72c *value, u32 value2)
{
    (void)value;
    (void)value2;
    return r2_tailcallee_000ca72c_000d7758(value->f_4, value2);
}
