/* GT PSP EBOOT 0x000ae9fc - true tail call to 0x000ae994. */
#include "r2_tail_ops.h"

u32 r2_tail_000ae9fc_op(GenTailObj_000ae9fc *value, u32 value2)
{
    (void)value;
    (void)value2;
    return r2_tailcallee_000ae9fc_000ae994(value->f_4, value2);
}
