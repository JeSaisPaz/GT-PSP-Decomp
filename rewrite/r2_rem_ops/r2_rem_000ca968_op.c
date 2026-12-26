/* GT PSP EBOOT 0x000ca968 - true tail call to 0x000d5c70. */
#include "r2_rem_ops.h"

u32 r2_rem_000ca968_op(GenTailObj_000ca968 *value)
{
    (void)value;
    return (u32) r2_tailcallee_000ca968_000d5c70(value->f_4);
}
