/* GT PSP EBOOT 0x000ee9a8 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000ee9a8_op(R2TailObjO *self, R2TailObjO *other)
{
    fn_str_oldsmoke_000eecec(gt_ptr_from_u32(self->u32_8), other->u32_1c);
    r2_ext_002edde0(other->u32_4, self->u32_8, 0x10000);
    return;
}
