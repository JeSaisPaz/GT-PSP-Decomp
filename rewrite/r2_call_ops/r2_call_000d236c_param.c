/* GT PSP EBOOT 0x000d236c - call leaf operation */
#include "r2_call_ops.h"
s32 r2_call_000d236c_param(u32 value, s32 value_b)
{
    u16 half;
    R2CallObjI  *object;
    s32 value_c;
    object = r2_ext_000d0d88(gt_ptr_from_u32(value));
    value_c = r2_ext_000d2358(gt_ptr_from_u32(value));
    if ((value_c != 2) && (object != 0)) {
        half = object[value_b].u16_0;
        value_b = (s32)(((u32)half << 0x18) | ((u32)(half >> 8) << 0x10)) >> 0x10;
    }
    return value_b;
}
