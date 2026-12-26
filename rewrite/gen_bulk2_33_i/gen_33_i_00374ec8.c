/* GT PSP EBOOT 0x00374ec8 - leaf helper */
#include "gen_bulk2_33_i.h"

s32 gen_33_i_00374ec8(s32 *object, u32 value2, u32 value3)
{
  s32 state;
  gen_data_005734a8 = 0;
  state = gen_callee_003739d8(value2, value3);
  if ((state == (-1)) && (gen_data_005734a8 != 0))
  {
    *object = gen_data_005734a8;
    return -1;
  }
  return state;
}
