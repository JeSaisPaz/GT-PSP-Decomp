/* GT PSP EBOOT 0x00127968 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_00127968_get_int_0x260(R2LeafOpObjAF *self)
{
    return self->s32_260 + 0x90;
}
