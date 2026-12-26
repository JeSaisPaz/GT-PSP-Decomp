/* GT PSP EBOOT 0x000b7db8 - adapted tail operation */
#include "r2_tail_ops.h"
s32 r2_tail_000b7db8_op(R2TailObjF *self)
{
    u32 value;
    u32 value_b;
    R2TailObjF  *object;
    u32 value_c[4];
    object = GT_LOAD_P(R2TailObjF, self->ptr_24);
    r2_ext_000c10b8(value_c, self->u32_1c, object->u8_10);
    value_b = (u32)object->u8_11;
    if (value_c[0] == value_b) {
        value_b = 0;
    }
    value = r2_ext_000c1324(value_c, value_b);
    return r2_ext_000c10c4(value_c, value);
}
