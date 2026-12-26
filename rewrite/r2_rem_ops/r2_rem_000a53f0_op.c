/* GT PSP EBOOT 0x000a53f0 - dispatch handle or return zero */
#include "r2_rem_ops.h"
float r2_rem_000a53f0_op(R2B02ObjA *self)
{
    u32 handle = (u32)self->s32_c;
    if (handle == 0) {
        return 0.0f;
    }
    return r2_ext_00142688(handle);
}
