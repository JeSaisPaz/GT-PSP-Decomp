/* GT PSP EBOOT 0x000d03a8 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000d03a8_op(R2TailObjL *self)
{
    r2_ext_00332018(self, 0, 0x78);
    self->u8_7a = 0xff;
    self->u8_78 = 0;
    self->u8_79 = 0;
    return;
}
