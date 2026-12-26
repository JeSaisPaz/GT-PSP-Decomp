/* GT PSP EBOOT 0x00127b04 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_00127b04_get_undefined4_0x260(R2LeafOpObjAG *self)
{
    return GT_LOAD_P(R2LeafOpObjAG, self->ptr_260)->u32_98;
}
