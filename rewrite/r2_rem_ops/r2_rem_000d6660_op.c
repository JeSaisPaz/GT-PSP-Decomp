/* GT PSP EBOOT 0x000d6660 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000d6660_op(R2B05ObjC *self)
{
    if (GT_LOAD_P(u32, self->ptr_u32p_154) == (u32*)0x0) {
        return 0;
    }
    return *GT_LOAD_P(u32, self->ptr_u32p_154);
}
