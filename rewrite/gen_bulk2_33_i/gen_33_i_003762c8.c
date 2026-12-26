/* GT PSP EBOOT 0x003762c8 - leaf helper */
#include "gen_bulk2_33_i.h"

s32 gen_33_i_003762c8(s32 *object, u32 value2, u32 value3, u32 value4)
{
  s32 state;
  gen_data_005734a8 = 0;
  state = gen_callee_0037348c(value2, value3, value4);
  if ((state == (-1)) && (gen_data_005734a8 != 0))
  {
    *object = gen_data_005734a8;
    return -1;
  }
  return state;
}
