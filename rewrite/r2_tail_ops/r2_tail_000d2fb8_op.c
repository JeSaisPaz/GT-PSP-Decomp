/* GT PSP EBOOT 0x000d2fb8 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d2fb8_op(R2TailObjM *self, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
    if ((s32)self->u32_640 == 0) {
        return;
    }
    r2_ext_000e2648((s32)self->u32_640, value2, value3, value4);
    return;
}
