/* GT PSP EBOOT 0x000a4fd0 - adapted Range 2 operation */
#include "r2_rem_ops.h"
float r2_rem_000a4fd0_op(R2B01ObjA *self, s32 value)
{
    return self->arr_f32_20[value];
}
