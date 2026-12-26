/* GT PSP EBOOT 0x0012e570 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_0012e570_get_int_0x100(R2LeafOpObjA *self)
{
    u32 value;
    value = 0;
    if ((self->s32_100 == -1) && (self->s32_104 == -1)) {
        value = 1;
    }
    return value ^ 1;
}
