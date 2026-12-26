/* GT PSP EBOOT 0x000c09fc - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000c09fc_get_undefined1_0x24(R2LeafOpObjF *self)
{
    return (u8) (GT_LOAD_P(R2LeafOpObjF, self->ptr_24)->u8_a4);
}
