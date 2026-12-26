/* GT PSP EBOOT 0x0010af6c - call leaf operation */
#include "r2_call_ops.h"
void r2_call_0010af6c_store_undefined4_0x8(R2CallObjM *self, R2CallObjM *other)
{
    u32 value;
    u32 pair[2]; /* passed by address: 0xc8 then 0xb8 */
    s32 value_c;
    value_c = other->s32_b8;
    if ((value_c != 0) || (other->s32_bc != 0)) {
        pair[0] = other->u32_c8;
        pair[1] = (u32) value_c;
        value = r2_ext_002b8388(gt_u32_from_ptr(r2_data_0049d784), gt_u32_from_ptr(pair));
        self->u32_8 = value;
    }
    return;
}
