/* GT PSP EBOOT 0x000a4f70 - adapted Range 2 operation */
#include "r2_rem_ops.h"
float r2_rem_000a4f70_op(R2B08ObjA *self)
{
    float value;
    if ((s32)self->u32_c == 0) {
        return 0.0f;
    }
    value = r2_ext_0015196c((s32)self->u32_c);
    return value;
}
