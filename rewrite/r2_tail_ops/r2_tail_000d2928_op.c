/* GT PSP EBOOT 0x000d2928 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000d2928_op(R2TailObjM *self, u32 value, u32 value_b_word)
{
    u8 value_b = (u8) value_b_word;
    R2TailObjM  *object;
    (void)value;
    object = r2_ext_000f4d58(gt_ptr_from_u32(self->u32_14c), value);
    if (object != 0) {
        object->u8_c = value_b;
    }
    return gt_u32_from_ptr(object);
}
