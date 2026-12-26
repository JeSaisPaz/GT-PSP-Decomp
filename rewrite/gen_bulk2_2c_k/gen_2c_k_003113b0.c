/* GT PSP EBOOT 0x003113b0 - leaf helper */
#include "gen_bulk2_2c_k.h"

s32 gen_2c_k_003113b0(u32 value, GenObj_2c_k_arg1_5e7e95 *value2, GenObj_2c_k_arg2_cd63f9 *object3)
{
  s32 state;
  u32 result;
  (void) value;
  state = gen_callee_0032fe50(value2->f_10, object3->f_0, object3->f_4);
  if (state < 0)
  {
    result = gen_callee_0031430c(state);
    value2->f_4 = result;
  }
  return state;
}
