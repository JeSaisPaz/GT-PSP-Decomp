/* GT PSP EBOOT 0x000b0398 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000b0398_op(R2B05ObjB *self)
{
    GT_STORE_P(self->vtable_0 , r2_data_004bf240);
    r2_ext_00360654(gt_u32_from_ptr(self));
    return;
}
