/* GT PSP EBOOT 0x000b0740 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000b0740_op(R2TailObjC *self)
{
    if (GT_LOAD_P(R2TailObjC, self->ptr_c)->s8_3 == '\x04') {
        return;
    }
    r2_ext_000b35d0(self->u32_2c, self->u32_30);
    return;
}
