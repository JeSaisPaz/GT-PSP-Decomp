/* GT PSP EBOOT 0x000a504c - adapted Range 2 operation */
#include "r2_rem_ops.h"
s32 r2_rem_000a504c_op(R2B01ObjA *self)
{
    return self->s32_1a0 != 0;
}
