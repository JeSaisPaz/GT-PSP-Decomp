/* GT PSP EBOOT 0x000e3228 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000e3228_op(R2TailObjD *self)
{
    R2TailObjD  *object;
    u32 value;
    value = 0;
    if ((s32)self->u32_8 != 0) {
        object = r2_ext_000db13c((s32)self->u32_8, self->u32_4);
        value = object->u32_7c;
    }
    return value;
}
