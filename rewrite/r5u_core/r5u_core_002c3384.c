/* GT PSP EBOOT 0x002c3384 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c3384(R5uObj_002c3384_value *value, u32 *object2, u32 *object3, u32 *object4)
{
  R5uFrame_002c3384 frame;
  s32 state;
  r5u_callee3_003304e0(gt_u32_from_ptr(value));
  state = sceAtracGetStreamDataInfo(value->f_2c, &frame.f_30, &frame.f_2c, frame.f_28);
  if ((-1) < state)
  {
    *object2 = frame.f_30;
    *object3 = frame.f_2c;
    *object4 = frame.f_28[0];
  }
  else
  {
    value->f_28 = 1;
  }
  r5u_callee_0033057c(value);
  return (u8) ((-1) < state);
}
