/* GT PSP EBOOT 0x002c3428 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c3428(R5uObj_002c3428_value *value, u32 value2)
{
  s32 state;
  r5u_callee3_003304e0(gt_u32_from_ptr(value));
  state = sceAtracAddStreamData(value->f_2c, value2);
  if ((-1) >= state)
  {
    value->f_28 = 1;
  }
  r5u_callee_0033057c(value);
  return (u8) ((-1) < state);
}
