/* GT PSP EBOOT 0x000bf858 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000bf858_op(R2TailObjF *self, R2TailObjC *other)
{
    u32 value;
    R2TailObjF  *object;
    float amount;
    object = GT_LOAD_P(R2TailObjF, self->ptr_24);
    amount = r2_ext_000bf808(self, other);
    if (amount < *(float *) (void *) &object->s8_98) {
        value = other->u32_10;
        *(float *) (void *) &object->s8_98 = amount;
        object->s8_a0 = (s8)value;
    }
    return;
}
