/* GT PSP EBOOT 0x0032b854 - leaf helper */
#include "gen_bulk2_2c_r.h"

s32 gen_2c_r_0032b854(s32 value, s32 value2)
{
  s32 state;
  s32 word;
  state = gen_callee_0032b5ac(gt_ptr_from_u32(value), value2);
  word = 0;
  if (state != 0)
  {
    word = (value + (value2 * 0x1a8)) + 0xb0;
  }
  return word;
}
