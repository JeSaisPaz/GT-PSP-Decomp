/* GT PSP EBOOT 0x000ee7f8 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000ee7f8_store_int_0x8(R2LeafOpObjF *self, s32 value)
{
    R2LeafOpObjF  *object;
    object = GT_LOAD_P(R2LeafOpObjF, self->ptr_8);
    (*(u8 *) (void *) &object->s32_195) = value == 3;
    (*(u8 *) (void *) &object->s32_196) = value == 0;
    object->u8_194 = 0;
    return;
}
