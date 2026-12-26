/* GT PSP EBOOT 0x000c234c - true tail call to 0x000c2304. */
#include "r2_rem_ops.h"

u32 r2_rem_000c234c_op(GenTailObj_000c234c *value, void *value2)
{
    (void)value;
    (void)value2;
    return r2_tailcallee_000c234c_000c2304(value->f_4, value2);
}
