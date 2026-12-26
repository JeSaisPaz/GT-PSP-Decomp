/* GT PSP EBOOT 0x000ada88 - true tail call to 0x000ada24. */
#include "r2_rem_ops.h"

u32 r2_rem_000ada88_op(GenTailObj_000ada88 *value, u32 value2)
{
    (void)value;
    (void)value2;
    return r2_tailcallee_000ada88_000ada24((u32)(value->f_4), (u32)(value2));
}
