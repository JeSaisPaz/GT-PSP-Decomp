/* GT PSP EBOOT 0x000ad8c0 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_000ad8c0_get_undefined4_0x2cc(R2LeafOpObjC *self, u32 value)
{
    if (3 < value) {
        value = 0;
    }
    return self->arr_u32_2cc[value];
}
