/* GT PSP EBOOT 0x000ab324 - adapted Range 2 operation */
#include "r2_rem_ops.h"
s32 r2_rem_000ab324_op(R2B01ObjB *self, s32 value)
{
    return self->s32_c + (value * 0x40);
}
