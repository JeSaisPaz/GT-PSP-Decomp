/* GT PSP EBOOT 0x000e8a80 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000e8a80_get_int_0x53c(R2LeafOpObjQ *self)
{
    s32 value;
    value = 0;
    if (self->s32_53c != self->s32_540) {
        value = self->s32_544 + (self->s32_53c * 0x20);
    }
    return value;
}
