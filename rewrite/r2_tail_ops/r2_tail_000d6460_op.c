/* GT PSP EBOOT 0x000d6460 - adapted tail operation */
#include "r2_tail_ops.h"
float r2_tail_000d6460_op(R2TailObjM *self)
{
    u32 object;
    if (self->u32_14 == 0 || self->s8_1e == 0)
        return 0.0f;
    object = r2_ext_000fa518(self->u32_14);
    if (object == 0)
        return 0.0f;
    return r2_ext_000f7028(object);
}
