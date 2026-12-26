/* GT PSP EBOOT 0x000aebc8 - true tail call to 0x000aeb4c. */
#include "r2_rem_ops.h"

void r2_rem_000aebc8_op(GenTailObj_000aebc8 *value, u32 value2, u32 value3)
{
    (void)value;
    (void)value2;
    (void)value3;
    r2_tailcallee_000aebc8_000aeb4c((u32)(value->f_4), value2, value3);
    return;
}
