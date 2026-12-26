/* GT PSP EBOOT 0x000cafe8 - leaf operation */
#include "r2_leaf_ops.h"
float r2_leaf_000cafe8_get_int_0x12c(R2LeafOpObjA *self)
{
    if ((self->s32_12c - 2U) < 2) {
        return gt_fpu_from_bits(self->u32_dc);
    }
    return gt_fpu_from_bits(self->u32_e4);
}
