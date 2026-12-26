/* GT PSP EBOOT 0x000abaf0 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000abaf0_op(R2B05ObjB *self)
{
    GT_STORE_P(self->vtable_0 , r2_data_004beee8);
    GT_STORE_P(self->ptr_4 , 0);
    return;
}
