/* GT PSP EBOOT 0x003170f4 - leaf helper */
#include "gen_bulk2_2c_m.h"

float gen_2c_m_003170f4(GenObj_2c_m_arg0_5d3873 *value)
{
  s32 state;
  s32 state2;
  float fvalue;
  float fvalue2;
  u64 result;
  result = gen_callee_00317000(value);
  gen_callee_003304e0(value);
  state2 = value->f_34;
  state = value->f_30;
  gen_callee_0033057c(value);
  if ((0 < state2) || ((fvalue = 0.0f, (state2 == 0) && (state != 0))))
  {
    fvalue = (float) gen_callee_0036af68((s32) result, (s32) (((u64) result) >> 0x20));
    fvalue2 = (float) gen_callee_0036af68(state, state2);
    fvalue = fvalue / fvalue2;
  }
  return fvalue;
}
