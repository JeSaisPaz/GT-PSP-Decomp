/* GT PSP EBOOT 0x000ca714 - true tail call to 0x000d5f80. */
#include "r2_rem_ops.h"

u32 r2_rem_000ca714_op(GenTailObj_000ca714 *value)
{
    (void)value;
    return r2_tailcallee_000ca714_000d5f80(value->f_4);
}
