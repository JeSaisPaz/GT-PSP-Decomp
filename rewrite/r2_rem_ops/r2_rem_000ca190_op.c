/* GT PSP EBOOT 0x000ca190 - adapted Range 2 operation */
#include "r2_rem_ops.h"
float r2_rem_000ca190_op(R2B07ObjB *self)
{
    float value;
    value = 0.0f;
    if (GT_LOAD_P(R2B07ObjC, self->ptr_4) != 0) {
        value = GT_LOAD_P(R2B07ObjC, self->ptr_4)->f_9c;
    }
    return value;
}
