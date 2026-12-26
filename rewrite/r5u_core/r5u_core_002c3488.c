/* GT PSP EBOOT 0x002c3488 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c3488(R5uObj_002c3488_value *value)
{
  R5uFrame_002c3488 frame;
  s32 state;
  u32 word;
  r5u_callee3_003304e0(gt_u32_from_ptr(value));
  frame.f_20[0] = 0;
  word = 0;
  state = sceAtracGetRemainFrame(value->f_2c, frame.f_20);
  if (state == 0)
  {
    word = 1;
    if ((frame.f_20[0] < 1) || (value->f_38 <= frame.f_20[0]))
    {
      word = 0;
    }
  }
  else
  {
    value->f_28 = 1;
  }
  r5u_callee_0033057c(value);
  return word;
}
