/* GT PSP EBOOT 0x000e3644 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void *r2_rem_000e3644_op(R2B05ObjB *self)
{
    GT_STORE_P(self->vtable_0 , r2_data_004bf7e8);
    return gt_ptr_from_u32(r2_ext_002ee0e8(self));
}
