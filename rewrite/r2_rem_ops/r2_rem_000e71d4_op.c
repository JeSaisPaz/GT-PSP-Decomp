/* GT PSP EBOOT 0x000e71d4 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000e71d4_op(R2B08ObjF *self, u32 value, s32 value_b)
{
    self->u32_590 = value;
    if (value_b < 1) {
        self->u32_594 = 100;
        return;
    }
    self->u32_594 = value_b;
    return;
}
