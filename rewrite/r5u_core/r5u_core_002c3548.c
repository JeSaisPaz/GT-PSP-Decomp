/* GT PSP EBOOT 0x002c3548 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c3548(R5uObj_002c3548_value *value, u32 value2, u32 *object3)
{
  R5uFrame_002c3548 frame;
  s32 offset;
  u32 word;
  r5u_callee3_003304e0(gt_u32_from_ptr(value));
  frame.f_20[0] = 0;
  word = 0;
  frame.f_20[1] = 0;
  offset = sceAtracDecodeData(value->f_2c, value2, object3, frame.f_20, frame.f_20 + 1);
  if (offset < 0)
  {
    word = 1;
    if ((offset + 0x7f9cffddU) < 2)
    {
      *object3 = 0;
    }
    else
    {
      word = 2;
      value->f_28 = 1;
    }
  }
  else
  {
    value->f_29 = frame.f_20[0] != 0;
  }
  r5u_callee_0033057c(value);
  return word;
}
