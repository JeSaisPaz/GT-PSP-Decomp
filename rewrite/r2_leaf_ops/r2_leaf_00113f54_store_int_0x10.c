/* GT PSP EBOOT 0x00113f54 - leaf operation */
#include "r2_leaf_ops.h"
void r2_leaf_00113f54_store_int_0x10(R2LeafOpObjF *self, s32 value)
{
    self->u32_10 = value;
    if (value < 1) {
        GT_LOAD_P(R2LeafOpObjF, self->ptr_8)->u8_2180 = 0;
        return;
    }
    GT_LOAD_P(R2LeafOpObjF, self->ptr_8)->u8_2180 = 1;
    return;
}
