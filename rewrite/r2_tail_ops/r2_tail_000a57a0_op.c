/* GT PSP EBOOT 0x000a57a0 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000a57a0_op(R2TailObjB *self, R2TailObjA *other)
{
    R2TailObjB  *object;
    if (GT_LOAD_P(R2TailObjB, self->ptr_8) != 0) {
        object = r2_ext_00151300(GT_LOAD_P(R2TailObjB, self->ptr_8)->u32_c, self->u32_4);
        other->u32_0 = object->u32_100;
        other->u32_4 = object->u32_104;
        other->u32_8 = object->u32_108;
        other->u32_c = object->u32_30;
    }
    return;
}
