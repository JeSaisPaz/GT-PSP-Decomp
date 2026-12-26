/* GT PSP EBOOT 0x000e49cc - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000e49cc_op(R2TailInitObj *self)
{
    self->byte_14 = 1;
    self->byte_13 = 1;
    self->byte_54 = 0;
    r2_ext_000cc8b0(&self->target_30);
}
