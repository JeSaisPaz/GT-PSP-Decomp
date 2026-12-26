/* GT PSP EBOOT 0x000e46d0 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000e46d0_op(R2TailObjN *self, R2TailObjN *other, R2TailObjN *third)
{
    R2TailObjN  *object;
    u32 value;
    R2TailObjN  *object_b;
    value = 0;
    if (self->s8_2b4 != '\0') {
        object_b = GT_LOAD_P(R2TailObjN, self->ptr_2e4);
        value = 1;
        if (object_b == 0) {
            other->s32_0 = (s32)self->s8_2a1;
            third->s32_0 = (s32)self->s8_2a0;
        } else {
            object = r2_ext_000e3ea0(self);
            value = 0;
            if (object != 0) {
                value = 1;
                if (object->s8_5 == '\0') {
                    value = 0;
                } else {
                    other->s32_0 = (s32)object_b->s8_3e;
                    third->s32_0 = (s32)GT_LOAD_P(R2TailObjN, self->ptr_2e4)->s8_3d;
                }
            }
        }
    }
    return value;
}
