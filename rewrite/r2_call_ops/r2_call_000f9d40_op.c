/* GT PSP EBOOT 0x000f9d40 - call leaf operation */
#include "r2_call_ops.h"
float r2_call_000f9d40_op(void *object1)
{
  (void) object1;
    R2CallObjM  *object;
    u32 value;
    object = r2_ext_000f99ac(object1);
    value = object->u32_c;
    return gt_fpu_from_bits((((value << 0x18) | (((value >> 8) & 0xff) << 0x10)) | (((value >> 0x10) & 0xff) << 8)) | (value >> 0x18));
}
