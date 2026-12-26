/* GT PSP EBOOT 0x002cf798 - leaf helper */
#include "gen_bulk2_2c_a.h"

u32 gen_2c_a_002cf798(GenObj_2c_a_arg0_61f7fe *value, void *value2)
{
  s32 state;
  u32 result;
  u64 key;
  result = value->f_1c;
  key = gen_callee_003191f4(value2);
  state = gen_callee_00319080(result, 0, (u32) key, (u32) (key >> 32));
  result = 0xffffffff;
  if ((-1) < state)
  {
    result = gen_callee_003191bc(value->f_1c, state);
  }
  return result;
}
