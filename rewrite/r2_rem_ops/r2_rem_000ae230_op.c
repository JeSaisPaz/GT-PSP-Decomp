/* GT PSP EBOOT 0x000ae230 - true tail call to 0x000ae1b4. */
#include "r2_rem_ops.h"

void r2_rem_000ae230_op(GenTailObj_000ae230 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    r2_tailcallee_000ae230_000ae1b4((u32)(value->f_4), value2, value3);
    return;
}
