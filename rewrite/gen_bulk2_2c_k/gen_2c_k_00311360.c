/* GT PSP EBOOT 0x00311360 - leaf helper */
#include "gen_bulk2_2c_k.h"

s32 gen_2c_k_00311360(u32 value, GenObj_2c_k_arg1_5e7e95 *value2)
{
  s32 state;
  u32 result;
  (void) value;
  gen_callee_0030c4f8(value, value2);
  state = gen_callee_0032fa24(value2->f_10);
  if (state < 0)
  {
    result = gen_callee_0031430c(state);
    value2->f_4 = result;
  }
  return state;
}
