/* GT PSP EBOOT 0x000d2958 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d2958_op(R2TailObjM *self, u32 value2)
{
  (void) value2;
    R2TailObjM  *object;
    u8 flag;
    object = r2_ext_000f4d58(gt_ptr_from_u32(self->u32_14c), value2);
    flag = 0;
    if (object != 0) {
        flag = object->u8_c;
    }
    return (u8) (flag);
}
