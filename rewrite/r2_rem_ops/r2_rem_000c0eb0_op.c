/* GT PSP EBOOT 0x000c0eb0 - true tail call to 0x000f6f74. */
#include "r2_rem_ops.h"

u32 r2_rem_000c0eb0_op(GenTailObj_000c0eb0 *value)
{
    return r2_tailcallee_000c0eb0_000f6f74(value->f_10);
}
