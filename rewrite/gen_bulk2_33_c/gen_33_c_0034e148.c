/* GT PSP EBOOT 0x0034e148 - leaf helper */
#include "gen_bulk2_33_c.h"

u32 gen_33_c_0034e148(u32 value, s8 value2)
{
  s32 state;
  do
  {
    state = gen_callee_0034e0f8(value, (s32) value2);
    if (state != 0)
    {
      return 1;
    }
    state = gen_callee_0034df74(gt_ptr_from_u32(value));
  }
  while (state == 0);
  return 0;
}
