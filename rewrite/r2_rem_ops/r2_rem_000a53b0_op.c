/* GT PSP EBOOT 0x000a53b0 - adapted Range 2 operation */
#include "r2_rem_ops.h"
float r2_rem_000a53b0_op(R2B08ObjA *self)
{
    float value;
    if ((s32)self->u32_c == 0) {
        return 0.0f;
    }
    value = r2_ext_001524fc((s32)self->u32_c);
    return value;
}
