/* GT PSP EBOOT 0x000d6f90 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d6f90_op(R2TailObjM *self, u32 value2)
{
  (void) value2;
    u32 value;
    if (((s32)self->u32_14 == 0) || (self->s8_1e == '\0')) {
        return 0xffffffff;
    }
    value = r2_ext_000fa620(gt_ptr_from_u32(*((u32 *) (((void *) self) + 0x14))), value2);
    return value;
}
