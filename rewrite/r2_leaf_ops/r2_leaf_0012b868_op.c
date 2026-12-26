/* GT PSP EBOOT 0x0012b868 - leaf operation */
#include "r2_leaf_ops.h"
u32 r2_leaf_0012b868_op(R2LeafOpObjAJ *self)
{
    return *GT_LOAD_P(u32, self->ptr_u32p_10);
}
