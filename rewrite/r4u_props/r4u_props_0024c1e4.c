/* GT PSP EBOOT 0x0024c1e4 - leaf helper */
#include "r4u_props.h"
#include "../include/gt_div.h"

u32 r4u_props_0024c1e4(u32 value, s32 value2, u32 value3, u32 value4, s32 value5, u32 *object6)
{
  R4uFrame_0024c1e4 frame;
  u32 result;
  (void) value;
  *object6 = 0x80460007;
  result = 0;
  if (value2 != 0)
  {
    frame.f_1c = value4 * value5;
    frame.f_20 = value3;
    result = r4u_callee_00308650(value2, &frame.f_20);
    result = gt_udiv(result, value4);
    *object6 = 0;
  }
  return result;
}
