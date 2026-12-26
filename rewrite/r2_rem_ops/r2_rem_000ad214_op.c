/* GT PSP EBOOT 0x000ad214 - adapted Range 2 operation */
#include "r2_rem_ops.h"
void r2_rem_000ad214_op(R2B08ObjA *self)
{
    GT_STORE_P(self->ptr_0 , (u8*)r2_data_004bef78);
    self->u32_18 = self->u32_18 & 0xfffffffc;
    self->u32_28 = 0;
    self->u32_4 = 0;
    self->u32_8 = 0;
    self->u32_c = 0;
    self->u32_10 = 0;
    self->u32_14 = 0;
    self->u32_1c = 0;
    self->u32_20 = 0;
    self->u32_24 = 0;
    return;
}
