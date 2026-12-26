/* GT PSP EBOOT 0x000d6adc - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000d6adc_get_int_0x130(R2LeafOpObjN *self)
{
    return (GT_LOAD_P(R2LeafOpObjN, self->ptr_130)->s32_40 != 0) || (GT_LOAD_P(R2LeafOpObjN, self->ptr_130)->s32_44 != 0);
}
