/* GT PSP EBOOT 0x000ca868 - true tail call to 0x000d7018. */
#include "r2_rem_ops.h"

u32 r2_rem_000ca868_op(GenTailObj_000ca868 *value)
{
    (void)value;
    return (u32) r2_tailcallee_000ca868_000d7018(value->f_4);
}
