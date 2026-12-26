/* GT PSP EBOOT 0x00309678 - leaf helper */
#include "gen_bulk2_2c_j.h"

float gen_2c_j_00309678(void)
{
  u32 result;
  u32 result2;
  s32 state;
  u32 result3;
  u32 result4;
  float fvalue;
  float fvalue2;
  u64 state2;
  u64 result5;
  state2 = gen_callee_003095fc();
  result3 = (u32) (state2 >> 0x20);
  result = (u32) state2;
  result5 = gen_callee_00309580();
  result4 = (u32) (result5 >> 0x20);
  result2 = (u32) result5;
  fvalue2 = 1.0f;
  if (state2 != 0)
  {
    state = gen_callee_0036ae4c(result, result3, 0, 0);
    if (state < 1)
    {
      fvalue2 = (float) gen_callee_0036af68((result & 1) | ((u32) (state2 >> 1)), (s32) ((state2 >> 1) >> 0x20));
      fvalue2 = fvalue2 + fvalue2;
    }
    else
    {
      fvalue2 = (float) gen_callee_0036af68(result, result3);
    }
  }
  state = gen_callee_0036ae4c(result2, result4, 0, 0);
  if (state < 1)
  {
    fvalue = (float) gen_callee_0036af68((result2 & 1) | ((u32) (result5 >> 1)), (s32) ((result5 >> 1) >> 0x20));
    fvalue = fvalue + fvalue;
  }
  else
  {
    fvalue = (float) gen_callee_0036af68(result2, result4);
  }
  return fvalue / fvalue2;
}
