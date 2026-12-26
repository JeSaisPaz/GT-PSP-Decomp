/* GT PSP EBOOT 0x00106e00 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_00106e00_op(R2CallObjM *self, u32 value, u32 value_b, u32 value_c, u32 value_d)
{
    u32 value_e;
    u32 value_f;
    u32 value_g;
    value_g = self->u32_0;
    value_e = r2_ext_00325e88(0, gt_ptr_from_u32(value), value_b);
    value_f = r2_ext_00325e88(value_e, gt_ptr_from_u32(value_c), value_d);
    return ((((value_g << 0x18) | (((value_g >> 8) & 0xff) << 0x10)) | (((value_g >> 0x10) & 0xff) << 8)) | (value_g >> 0x18)) == value_f;
}
