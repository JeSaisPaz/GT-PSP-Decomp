/* GT PSP EBOOT 0x000a615c - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000a615c_op(R2TailObjA *self)
{
    R2TailObjA  *object;
    u32 value;
    object = r2_ext_000a66d8((s32)self->u32_8 + 0x270);
    value = 0;
    if (object != 0) {
        value = object->u32_38;
    }
    return value;
}
