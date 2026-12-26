/* GT PSP EBOOT 0x000ca3cc - adapted Range 2 operation */
#include "r2_rem_ops.h"
u64 r2_rem_000ca3cc_op(R2B08ObjC *self)
{
    u32 value;
    u32 value_b;
    R2B08ObjD  *object;
    object = GT_LOAD_P(R2B08ObjD, self->ptr_4);
    value = 0;
    value_b = 0;
    if (object != 0) {
        value = object->u32_8;
        value_b = object->u32_c;
    }
    return r2_concat44(value_b, value);
}
