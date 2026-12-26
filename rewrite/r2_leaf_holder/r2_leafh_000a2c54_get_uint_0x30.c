/* GT PSP EBOOT 0x000a2c54 - holder leaf operation */
#include "r2_leaf_holder.h"
u32 r2_leafh_000a2c54_get_uint_0x30(R2HoldRef1 *self)
{
    return ((GT_LOAD_P(R2HoldObjA, self->object)->u32_30 >> 0x18) & 3) >> 1;
}
