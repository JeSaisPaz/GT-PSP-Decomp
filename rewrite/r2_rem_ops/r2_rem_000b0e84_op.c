/* GT PSP EBOOT 0x000b0e84 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000b0e84_op(R2B04ObjB *self)
{
    GT_STORE_P(self->vtable_0 , r2_data_004bf240);
    return;
}
