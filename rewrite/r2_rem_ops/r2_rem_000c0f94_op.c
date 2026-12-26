/* GT PSP EBOOT 0x000c0f94 - true tail call to 0x000f6ed4. */
#include "r2_rem_ops.h"

u32 r2_rem_000c0f94_op(GenTailObj_000c0f94 *value)
{
    return r2_tailcallee_000c0f94_000f6ed4(value->f_10);
}
