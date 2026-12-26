/* GT PSP EBOOT 0x000ca820 - true tail call to 0x000d6880. */
#include "r2_rem_ops.h"

u32 r2_rem_000ca820_op(GenTailObj_000ca820 *value)
{
    (void)value;
    return r2_tailcallee_000ca820_000d6880(value->f_4);
}
