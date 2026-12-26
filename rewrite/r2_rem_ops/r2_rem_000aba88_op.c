/* GT PSP EBOOT 0x000aba88 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000aba88_op(R2B08ObjB *self)
{
    GT_STORE_P(self->ptr_0 , (u8*)r2_data_004bef18);
    self->u8_20 = 1;
    self->u32_4 = 0;
    self->u32_8 = 0;
    self->u32_c = 0;
    self->u32_10 = 0;
    self->u32_14 = 0;
    self->u32_18 = 0;
    self->u32_1c = 0;
    return;
}
