/* GT PSP EBOOT 0x000d72c8 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d72c8_op(R2TailObjM *self, u32 value2)
{
  (void) value2;
    return r2_ext_000cdf88(gt_ptr_from_u32(self->u32_618), value2);
}
