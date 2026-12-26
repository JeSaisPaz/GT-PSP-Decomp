/* GT PSP EBOOT 0x000eb918 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000eb918_get_char_0xcb(R2LeafOpObjT *self)
{
    return '\0' < self->s8_cb;
}
