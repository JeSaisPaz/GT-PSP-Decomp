/* GT PSP EBOOT 0x002c3140 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c3140(R5uObj_002c3140_value *value)
{
  u32 result;
  if ((-1) < value->f_2c)
  {
    r5u_callee3_003304e0(gt_u32_from_ptr(value));
    result = value->f_2c_u32;
    value->f_2c_u32 = 0xffffffff;
    sceAtracReleaseAtracID(result);
    r5u_callee_0033057c(value);
  }
  return 1;
}
