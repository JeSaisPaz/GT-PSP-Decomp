/* GT PSP EBOOT 0x000e44b8 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_000e44b8_store_int_0x2e4(R2LeafOpObjO *self, u32 value, u32 value_b, u32 value_c)
{
    R2LeafOpObjO  *object;
    (void)value;
    object = GT_LOAD_P(R2LeafOpObjO, self->ptr_2e4);
    self->u32_2d8 = value_b;
    self->u32_2dc = value_c;
    if ((object != 0) && ((s32)self->u32_1c == 0)) {
        object->u32_18 = value_b;
        object->u32_1c = value_c;
    }
    return;
}
