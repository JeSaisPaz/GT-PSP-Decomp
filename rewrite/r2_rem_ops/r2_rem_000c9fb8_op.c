/* GT PSP EBOOT 0x000c9fb8 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000c9fb8_op(R2B06ObjG *self)
{
    u32 value;
    value = 1;
    if ((GT_LOAD_P(u32, self->ptr_u32p_4) == (u32*)0x0) || ((*GT_LOAD_P(u32, self->ptr_u32p_4) & 4) == 0)) {
        value = 0;
    }
    return value;
}
