/* GT PSP EBOOT 0x000a4b64 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000a4b64_op(R2TailObjA *self, R2TailObjA *other)
{
    if ((s32)self->u32_c != 0) {
        other->u32_0 = r2_f32_bits(r2_ext_00152184(r2_bits_f32(self->u32_34), self->u32_c));
        other->u32_4 = r2_f32_bits(r2_ext_00152098(r2_bits_f32(self->u32_34), self->u32_c));
        other->u32_8 = r2_f32_bits(r2_ext_0015201c(r2_bits_f32(self->u32_34), self->u32_c));
    }
    return;
}
