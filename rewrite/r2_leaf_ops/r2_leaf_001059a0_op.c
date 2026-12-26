/* GT PSP EBOOT 0x001059a0 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_001059a0_op(R2LeafOpObjAB *self)
{
    u16 half;
    half = 0;
    if (GT_LOAD_P(u16, self->ptr_u16p_10) != (u16*)0x0) {
        half = *GT_LOAD_P(u16, self->ptr_u16p_10);
    }
    return (u16) (half);
}
