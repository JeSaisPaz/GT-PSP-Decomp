/* GT PSP EBOOT 0x00311020 - leaf helper */
#include "gen_bulk2_2c_k.h"

s32 gen_2c_k_00311020(u32 value, GenObj_2c_k_arg1_b8a593 *value2, GenObj_2c_k_arg2_cd63f9 *object3)
{
  u32 result;
  s32 state;
  (void) value;
  state = -1;
  if (value2->f_c == 0)
  {
    state = gen_callee_00476818(value2->f_10, object3->f_0, object3->f_4);
    if (state < 0)
    {
      result = gen_callee_0031430c(state);
      value2->f_4 = result;
    }
  }
  else
  {
    value2->f_4 = 2;
  }
  return state;
}
