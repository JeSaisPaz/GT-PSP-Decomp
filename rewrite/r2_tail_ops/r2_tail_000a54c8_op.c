/* GT PSP EBOOT 0x000a54c8 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000a54c8_op(R2TailObjA *self)
{
    s32 value;
    if ((self->s32_10 == 0) || (value = r2_ext_000a1984(self->s32_10), value != 1)) {
        return 0;
    }
    return 1;
}
