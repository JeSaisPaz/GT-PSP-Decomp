/* GT PSP EBOOT 0x000ca140 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000ca140_op(R2B07ObjA *self)
{
    u32 value;
    value = 1;
    if ((GT_LOAD_P(u32, self->ptr_u32p_4) == (u32*)0x0) || ((*GT_LOAD_P(u32, self->ptr_u32p_4) & 0x40) == 0)) {
        value = 0;
    }
    return value;
}
