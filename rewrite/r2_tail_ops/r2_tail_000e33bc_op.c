/* GT PSP EBOOT 0x000e33bc - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000e33bc_op(R2TailObjD *self)
{
    R2TailObjD  *object;
    if (((s32)self->u32_8 == 0) || (object = r2_ext_000db13c((s32)self->u32_8, self->u32_4), object->s8_199 == '\0')) {
        return 0;
    }
    return 1;
}
