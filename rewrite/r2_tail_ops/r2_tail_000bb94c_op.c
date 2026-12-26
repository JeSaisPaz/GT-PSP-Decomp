/* GT PSP EBOOT 0x000bb94c - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000bb94c_op(u32 value_word, R2TailObjF *self)
{
    u8 value = (u8) value_word;
    R2TailObjF  *object;
    object = GT_LOAD_P(R2TailObjF, self->ptr_24);
    object->u8_15 = value;
    object->u32_84 = 0;
    object->u8_10 = value;
    object->u32_20 = 0;
    object->u32_54 = 0;
    object->u32_7c = 0;
    object->u32_80 = 0;
    r2_ext_000bb82c(self);
    return;
}
