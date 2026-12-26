/* GT PSP EBOOT 0x000e48c4 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000e48c4_get_byte_0x2b4(R2LeafOpObjO *self, u32 value, u32 value_b, s32 value_c)
{
    u8 flag;
    (void)value;
    flag = self->u8_2b4 ^ 1;
    if ((self->u8_2b4 == 0) && (flag = 1, (s32)self->u32_c != 0)) {
        if (self->s8_11 == '\0') {
            if (value_c <= self->s32_2d4) {
                if (self->s32_2d4 == value_c) {
                    if (value_b <= self->u32_2d0) {
                        flag = 0;
                    }
                } else {
                    flag = 0;
                }
            }
        } else {
            flag = 0;
        }
    }
    return (u8) (flag);
}
