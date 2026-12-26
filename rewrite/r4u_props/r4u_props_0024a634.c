/* GT PSP EBOOT 0x0024a634 - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024a634(R4uObj_0024a634_value *value, u32 value2, u32 value3, u8 value4)
{
  R4uFrame_0024a634 frame;
  u32 result;
  r4u_callee_00249ec8(frame.f_50, value, value4 ^ 1);
  value->f_70 = 0xffffffff;
  if ((value->f_58 & 0x1000) == 0)
  {
    result = r4u_callee2_00331f60(value2, value2, value3);
    result = r4u_callee_0024a084(frame.f_50, value2, result);
  }
  else
  {
    result = r4u_callee_00332358(frame.f_50, value2, gt_ptr_from_u32(value3));
  }
  r4u_callee_0024a6f4(value, 0, value4 ^ 1);
  r4u_callee_00249f28(frame.f_50);
  return result;
}
