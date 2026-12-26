/* GT PSP EBOOT 0x003171e4 - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_003171e4(GenObj_2c_m_arg0_daab82 *value)
{
  u32 offset;
  s32 offset2;
  u32 state;
  s32 offset3;
  u64 result;
  result = gen_callee_0032a05c();
  offset2 = (s32) (((u64) result) >> 0x20);
  offset = (u32) result;
  gen_callee_003304e0(value);
  offset3 = value->f_2c;
  state = offset - value->f_28;
  if (offset3 < 1)
  {
    if (offset3 != 0)
    {
      value->f_28_u32 = offset;
      goto label_1;
    }
    if (value->f_28 == 0)
    {
      value->f_28_u32 = offset;
      goto label_1;
    }
  }
  value->f_30 = state;
  value->f_34 = (offset2 - offset3) - ((u32) (offset < state));
  value->f_28_u32 = offset;
  label_1:
  value->f_2c = offset2;

  gen_callee_0033057c(value);
  return;
}
