/* GT PSP EBOOT 0x000ca724 - true tail call to 0x000d6160. */
#include "r2_rem_ops.h"

u32 r2_rem_000ca724_op(GenTailObj_000ca724 *value)
{
    (void)value;
    return r2_tailcallee_000ca724_000d6160(value->f_4);
}
