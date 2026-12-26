/* GT PSP EBOOT 0x00121b70 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00121b70_store_undefined4_0x4(R2CallObjM *self, u32 value, u32 value_b)
{
    (void)value;
    r2_ext_00121b68(self, value);
    self->u32_4 = value_b;
    return;
}
