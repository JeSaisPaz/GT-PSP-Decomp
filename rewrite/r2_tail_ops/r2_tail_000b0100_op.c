/* GT PSP EBOOT 0x000b0100 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000b0100_op(R2TailObjD *self)
{
    r2_tail_000b0080_op(self, 1);
}
