/* GT PSP EBOOT 0x000e6ad4 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000e6ad4_op(R2B05ObjB *self)
{
    GT_STORE_P(self->vtable_0 , r2_data_004bf800);
    return r2_ext_000e7168(self);
}
