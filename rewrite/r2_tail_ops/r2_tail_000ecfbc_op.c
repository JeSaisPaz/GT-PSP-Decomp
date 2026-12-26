/* GT PSP EBOOT 0x000ecfbc - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000ecfbc_op(R2TailObjP *self)
{
    r2_ext_00332018(self, 0, 0x40);
    self->u16_34 = 0xffff;
    self->u16_1c = 0xffff;
    self->u16_1e = 0xffff;
    return;
}
