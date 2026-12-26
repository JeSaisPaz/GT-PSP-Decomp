/* GT PSP EBOOT 0x000d5c34 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d5c34_op(R2TailObjM *self, u32 value2, u32 value3)
{
  (void) value2;
    if ((s32)self->u32_640 == 0) {
        return;
    }
    r2_ext_000e1c1c((s32)self->u32_640, value2, value3);
    return;
}
