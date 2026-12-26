/* GT PSP EBOOT 0x0037c438 - leaf helper */
#include "gen_bulk2_33_j.h"

s32 gen_33_j_0037c438(s32 *object, u32 value2, u32 value3, u32 value4)
{
  s32 state;
  gen_data_005734a8 = 0;
  state = gen_callee_003738b0(value2, value3, value4);
  if ((state == (-1)) && (gen_data_005734a8 != 0))
  {
    *object = gen_data_005734a8;
    return -1;
  }
  return state;
}
