/* GT PSP EBOOT 0x00113a98 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_00113a98_get_undefined4_0xc(R2LeafOpObjAC *self)
{
    return GT_LOAD_P(R2LeafOpObjAC, self->ptr_c)->u32_1fc0;
}
