/* GT PSP EBOOT 0x000a2628 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000a2628_op(u32 value, R2TailObjA *self)
{
    s8 flag;
    R2TailObjA  *object;
    s32 value_b;
    (void)value;
    object = r2_ext_000a2608(gt_ptr_from_u32(value));
    if (-1 < (s32)self->u32_0) {
        object->s8_161 = (s8)(s32)self->u32_0;
    }
    if (-1 < (s32)self->u32_4) {
        object->s8_162 = (s8)(s32)self->u32_4;
    }
    if (-1 < (s32)self->u32_8) {
        object->s8_163 = (s8)(s32)self->u32_8;
    }
    value_b = (s32)self->u32_c;
    if (value_b < 0) {
        value_b = self->s32_10;
    } else {
        flag = '\0';
        if (value_b != 0) {
            flag = '\v' - (s8)value_b;
        }
        object->s8_14e = flag;
        value_b = self->s32_10;
    }
    if (-1 < value_b) {
        object->s8_126 = (s8)value_b;
    }
    return;
}
