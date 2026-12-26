/* GT PSP EBOOT 0x000e3284 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000e3284_op(R2TailObjF *self)
{
    u32 value;
    u32 value_b;
    R2TailObjF  *object;
    object = GT_LOAD_P(R2TailObjF, self->ptr_8);
    if (object == 0) {
        return 0;
    }
    value_b = self->u32_4;
    value = r2_ext_00113888(object->u32_5c8);
    value = r2_ext_000db324(object, value_b, value);
    return value;
}
