/* GT PSP EBOOT 0x00310ec0 - leaf helper */
#include "gen_bulk2_2c_k.h"

u32 gen_2c_k_00310ec0(u32 value, u32 value2)
{
  s32 state;
  u32 result;
  (void) value;
  state = gen_callee_00476868(value2);
  if (state < 0)
  {
    result = gen_callee_0031430c(state);
    return result;
  }
  return 0;
}
