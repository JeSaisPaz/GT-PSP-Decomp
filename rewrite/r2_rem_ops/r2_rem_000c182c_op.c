/* GT PSP EBOOT 0x000c182c - true tail call to 0x000c1658. */
#include "r2_rem_ops.h"

u32 r2_rem_000c182c_op(GenTailObj_000c182c *value, u32 value2, void *value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    return r2_tailcallee_000c182c_000c1658(value->f_4, value2, value3);
}
