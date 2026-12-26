/* GT PSP EBOOT 0x000a5a0c - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000a5a0c_op(R2TailObjB *self)
{
    u32 value = self->u32_c;
    if (((s32)value == 0) && (GT_LOAD_P(R2TailObjB, self->ptr_8) != 0)) {
        value = r2_ext_00138780(GT_LOAD_P(R2TailObjB, self->ptr_8)->u32_c, self->u32_4);
        self->u32_c = value;
    }
    return value;
}
