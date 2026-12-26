/* GT PSP EBOOT 0x0012d900 - leaf operation */
#include "r2_leaf_ops.h"
u64 r2_leaf_0012d900_get_undefined8_0x4(R2LeafOpObjA *self)
{
    return (u64)GT_LOAD_P(R2LeafOpObjA, self->ptr_4)->u32_8;
}
