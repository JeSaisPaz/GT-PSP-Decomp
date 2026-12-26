/* GT PSP EBOOT 0x000d60bc - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000d60bc_get_char_0x30(R2LeafOpObjN *self)
{
    return self->s8_30 != '\x03';
}
