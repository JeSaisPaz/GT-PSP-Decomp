/* GT PSP EBOOT 0x000ed358 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000ed358_op(R2TailObjI *self)
{
    u32 value;
    s32 value_b;
    u32 value_c;
    value = r2_ext_000eb910(self->u32_18);
    value_c = 0;
    if (4 < value) {
        value_b = r2_ext_000eb918(self->u32_18);
        value_c = 1;
        if (value_b != 0) {
            value_c = 0;
        }
    }
    return value_c;
}
