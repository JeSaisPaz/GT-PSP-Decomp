/* GT PSP EBOOT 0x000a5b54 - adapted Range 2 operation */
#include "r2_rem_ops.h"
float r2_rem_000a5b54_op(R2B06ObjA *self)
{
    float value;
    value = 0.0f;
    if (GT_LOAD_P(R2B06ObjB, self->ptr_c) != 0) {
        value = GT_LOAD_P(R2B06ObjB, GT_LOAD_P(R2B06ObjB, self->ptr_c)->ptr_c)->f_1360;
    }
    return value;
}
