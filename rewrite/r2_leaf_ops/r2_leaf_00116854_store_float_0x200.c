/* GT PSP EBOOT 0x00116854 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_00116854_store_float_0x200(R2LeafOpObjY *self, s32 value)
{
    self->u32_200 = r2_f32_bits((float)(float)value);
    return;
}
