/* GT PSP EBOOT 0x000e3730 - leaf operation (pointer return/params) */
#include "r2_leaf_ptr.h"
void r2_leafp_000e3730_op(R2LeafPObjB *self)
{
    u32 value;
    self->u32_0 = 0;
    self->u32_4 = 0;
    value = 0;
    self->u32_8 = 0;
    self->u32_c = 0;
    self->u32_10 = 0;
    self->u32_14 = 0;
    self->u32_18 = 0;
    self->u32_1c = 0;
    self->u32_20 = 0x481907ff;
    self->u32_2c = 0x481907ff;
    self->u32_28 = 0x481907ff;
    self->u32_24 = 0;
    for (value = 0; value != 0x14; value++) {
        self->arr_30[value] = 0x481907ff;
    }
    return;
}
