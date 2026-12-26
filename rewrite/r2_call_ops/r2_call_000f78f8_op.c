/* GT PSP EBOOT 0x000f78f8 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_000f78f8_op(u32 value, u32 value_b, u32 value_c, u32 value_d, u32 value_e)
{
    r2_ext_00375bac(gt_ptr_from_u32(value_b), gt_ptr_from_u32(value_d), 0xc);
    r2_ext_00375bac(gt_ptr_from_u32(value_c), gt_ptr_from_u32(value_e), 0xc);
    return r2_ext_000f73d8(gt_ptr_from_u32(value), gt_ptr_from_u32(value_b), gt_ptr_from_u32(value_c), 0);
}
