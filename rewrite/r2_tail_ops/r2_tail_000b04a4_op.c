/* GT PSP EBOOT 0x000b04a4 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000b04a4_op(R2TailObjC *self)
{
    s32 value;
    u32 value_b;
    value = r2_ext_000d90e4(self->u32_10, self->u32_14);
    value_b = 0xffffffff;
    if (value == 0) {
        value_b = (u32)(GT_LOAD_P(R2TailObjC, self->ptr_c)->s8_69e == '\x04');
    }
    return value_b;
}
