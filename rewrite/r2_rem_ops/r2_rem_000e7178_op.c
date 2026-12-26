/* GT PSP EBOOT 0x000e7178 - adapted Range 2 operation */
#include "r2_rem_ops.h"
u32 r2_rem_000e7178_op(R2B05ObjB *self)
{
    GT_STORE_P(self->vtable_0 , r2_data_004bf8b8);
    return r2_ext_000e912c(self);
}
