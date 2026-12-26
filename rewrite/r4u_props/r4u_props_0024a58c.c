/* GT PSP EBOOT 0x0024a58c - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024a58c(R4uObj_0024a58c_value *value, u32 value2, u8 value3)
{
  R4uFrame_0024a58c frame;
  u32 result;
  r4u_callee_00249ec8(frame.f_40, value, value3 ^ 1);
  if ((value->f_58 & 0x1000) == 0)
  {
    result = r4u_callee_00331f60(value2, value2);
    result = r4u_callee_0024a084(frame.f_40, value2, result);
  }
  else
  {
    result = r4u_callee_0024a198(frame.f_40, gt_ptr_from_u32(value2));
  }
  r4u_callee_0024a6f4(value, 0, value3 ^ 1);
  r4u_callee_00249f28(frame.f_40);
  return result;
}
