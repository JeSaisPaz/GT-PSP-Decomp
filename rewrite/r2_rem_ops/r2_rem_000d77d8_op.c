/* GT PSP EBOOT 0x000d77d8 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000d77d8_op(R2B05ObjD *self)
{
    if (GT_LOAD_P(u32, self->ptr_u32p_5d4) == (u32*)0x0) {
        return 0;
    }
    return *GT_LOAD_P(u32, self->ptr_u32p_5d4);
}
