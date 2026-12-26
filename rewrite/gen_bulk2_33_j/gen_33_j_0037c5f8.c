/* GT PSP EBOOT 0x0037c5f8 - leaf helper */
#include "gen_bulk2_33_j.h"

s32 gen_33_j_0037c5f8(s32 *object, u32 value2)
{
  s32 state;
  gen_data_005734a8 = 0;
  state = gen_callee_00373954(value2);
  if ((state == (-1)) && (gen_data_005734a8 != 0))
  {
    *object = gen_data_005734a8;
    return -1;
  }
  return state;
}
