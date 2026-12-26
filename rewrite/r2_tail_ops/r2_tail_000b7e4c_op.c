/* GT PSP EBOOT 0x000b7e4c - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000b7e4c_op(u32 value, R2TailObjF *self)
{
    R2TailObjF  *object;
    R2TailObjF  *object_b;
    (void)value;
    r2_ext_000c0d28(self);
    if (((s8)GT_LOAD_P(R2TailObjF, self->ptr_8)->u8_3 != '\x02') || (object = GT_LOAD_P(R2TailObjF, self->ptr_18), object->s8_98 == '\0')) {
        return;
    }
    if (((u8) object->s8_97) == '\0') {
        if (((u8) object->s8_99) == '\0') {
            return;
        }
        object_b = GT_LOAD_P(R2TailObjF, self->ptr_24);
    } else {
        object_b = GT_LOAD_P(R2TailObjF, self->ptr_24);
    }
    object_b->u16_68 = CONCAT11(((u8) object->s8_99), ((u8) object->s8_97));
    r2_ext_000b757c(object_b);
    return;
}
