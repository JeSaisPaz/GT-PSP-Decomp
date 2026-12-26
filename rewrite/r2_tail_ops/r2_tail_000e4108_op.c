/* GT PSP EBOOT 0x000e4108 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000e4108_op(R2TailObjF *self)
{
    s32 value;
    u8 flag;
    value = r2_ext_00316844();
    flag = 0;
    if (value == 0) {
        flag = 1;
        if (self->s32_c == 0) {
            flag = 0;
        } else if ((((s8)self->u8_10 == '\0') && (flag = 0, (s8)self->u8_11 != '\0')) && (GT_LOAD_P(R2TailObjF, self->ptr_2b0)->s32_2c == 0)) {
            self->u8_10 = 1;
            self->u8_11 = 0;
            flag = 1;
        }
    }
    return (u8) (flag);
}
