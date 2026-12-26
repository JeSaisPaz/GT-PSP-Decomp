/* GT PSP EBOOT 0x000ecf4c - adapted Range 2 operation */
#include "r2_rem_ops.h"
float r2_rem_000ecf4c_op(R2B02ObjH *self)
{
    return (float)self->u16_0 / 60.0f;
}
