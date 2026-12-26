/* GT PSP EBOOT 0x000ad9e0 - true tail call to 0x000ad8c0. */
#include "r2_rem_ops.h"

u32 r2_rem_000ad9e0_op(GenTailObj_000ad9e0 *value, u32 value2)
{
    (void)value;
    (void)value2;
    return r2_tailcallee_000ad9e0_000ad8c0((u32)(value->f_4), (u32)(value2));
}
