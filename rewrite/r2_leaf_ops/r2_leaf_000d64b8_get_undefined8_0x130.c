/* GT PSP EBOOT 0x000d64b8 - leaf operation */
#include "r2_leaf_ops.h"
u64 r2_leaf_000d64b8_get_undefined8_0x130(R2LeafOpObjN *self)
{
    return GT_LOAD_P(R2LeafOpObjN, self->ptr_130)->u64_20;
}
