/* GT PSP EBOOT 0x000abb14 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000abb14_op(R2B04ObjB *self)
{
    GT_STORE_P(self->vtable_0 , r2_data_004be158);
    return;
}
