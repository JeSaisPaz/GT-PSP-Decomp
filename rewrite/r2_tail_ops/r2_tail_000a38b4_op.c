/* GT PSP EBOOT 0x000a38b4 - adapted tail operation */
#include "r2_tail_ops.h"
u32 r2_tail_000a38b4_op(R2TailObjA *self, R2TailObjA *other)
{
    return r2_ext_000a36f8(self->u32_0, other->u32_0);
}
