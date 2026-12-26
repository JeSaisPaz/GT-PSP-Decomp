/* GT PSP EBOOT 0x0011c0cc - call leaf operation */
#include "r2_call_ops.h"
void r2_call_0011c0cc_store_undefined4_0x244(R2CallObjT *self, u32 value2, u32 value3)
{
  (void) value2;
  (void) value3;
    u32 value;
    value = r2_ext_0011c064(gt_u32_from_ptr(self), value2, value3);
    self->u32_244 = value;
    return;
}
