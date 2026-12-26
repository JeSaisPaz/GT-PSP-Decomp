/* GT PSP EBOOT 0x00106e68 - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_00106e68_op(R2CallObjM *self, void *object2, u32 value3)
{
    u32 value;
    u32 value_b;
    value_b = self->u32_0;
    value = r2_ext_00325e88(0, object2, value3);
    return ((((value_b << 0x18) | (((value_b >> 8) & 0xff) << 0x10)) | (((value_b >> 0x10) & 0xff) << 8)) | (value_b >> 0x18)) == value;
}
