/* GT PSP EBOOT 0x000e7300 - leaf operation */
#include "r2_leaf_ops.h"
s32 r2_leaf_000e7300_get_int_0x530(R2LeafOpObjP *self)
{
    return self->s32_530 != 0;
}
