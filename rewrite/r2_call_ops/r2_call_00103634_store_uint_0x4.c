/* GT PSP EBOOT 0x00103634 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00103634_store_uint_0x4(R2CallObjM *self, s32 value)
{
    u32 value_b;
    u32 value_c;
    u32 value_d;
    value_c = self->u32_4;
    value_d = ((((value_c << 0x18) | (((value_c >> 8) & 0xff) << 0x10)) | (((value_c >> 0x10) & 0xff) << 8)) | (value_c >> 0x18)) + value;
    value_c = (value_d >> 8) & 0xff;
    value_b = (value_d >> 0x10) & 0xff;
    self->u32_4 = (((value_d * 0x1000000) | (value_c << 0x10)) | (value_b << 8)) | (value_d >> 0x18);
    r2_ext_0010415c(gt_ptr_from_u32(((((value_d >> 0x18) << 0x18) | (value_b << 0x10)) | (value_c << 8)) | (value_d & 0xff)));
    return;
}
