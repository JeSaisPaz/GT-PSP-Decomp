/* GT PSP EBOOT 0x00113af0 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_00113af0_get_undefined1_0xc(R2LeafOpObjAC *self)
{
    return (u8) (GT_LOAD_P(R2LeafOpObjAC, self->ptr_c)->u8_2106);
}
