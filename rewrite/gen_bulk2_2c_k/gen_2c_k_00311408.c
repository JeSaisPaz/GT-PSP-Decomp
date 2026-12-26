/* GT PSP EBOOT 0x00311408 - leaf helper */
#include "gen_bulk2_2c_k.h"

s64 gen_2c_k_00311408(u32 value, GenObj_2c_k_arg1_b8a593 *value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  u32 result;
  s64 state;
  (void) value;
  (void) value4;
  state = -1;
  if (value2->f_c == 0)
  {
    state = gen_callee_0032fb30(value2->f_10, (s64) (((u64) value6 << 32) | value5), value3);
    if (state < 0)
    {
      result = gen_callee_0031430c((s32) state);
      value2->f_4 = result;
    }
  }
  else
  {
    value2->f_4 = 2;
  }
  return state;
}
