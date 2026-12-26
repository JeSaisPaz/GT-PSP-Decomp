/* GT PSP EBOOT 0x000e3468 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000e3468_op(R2TailObjD *self)
{
    R2TailObjD  *object;
    u8 flag;
    flag = 0;
    if ((s32)self->u32_8 != 0) {
        object = r2_ext_000db13c((s32)self->u32_8, self->u32_4);
        flag = object->u8_3c;
    }
    return (u8) (flag);
}
