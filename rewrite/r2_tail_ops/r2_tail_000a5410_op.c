/* GT PSP EBOOT 0x000a5410 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000a5410_op(R2TailObjA *self)
{
    u32 value;
    value = 0;
    if (self->s32_10 != 0) {
        value = r2_ext_000a2c54(self->s32_10);
    }
    return value;
}
