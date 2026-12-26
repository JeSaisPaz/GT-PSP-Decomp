/* GT PSP EBOOT 0x000ab0f8 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000ab0f8_op(R2B05ObjB *self)
{
    GT_STORE_P(self->vtable_0 , r2_data_004bef48);
    r2_ext_00360654(gt_u32_from_ptr(self));
    return;
}
