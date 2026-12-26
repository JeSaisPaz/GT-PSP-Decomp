/* GT PSP EBOOT 0x0033b980 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

u32 gen_2c_u_nt_0033b980(s32 value, s32 value2)
{
  s32 state;
  u32 result;
  state = gen_callee_0033b910(value);
  if (state == 0)
  {
    state = gen_callee2_00332170(gt_ptr_from_u32((u32)(value + 4)), gt_ptr_from_u32((u32)(value2 + 4)), 4);
    result = (u32) (state == 0);
  }
  else
  {
    result = gen_callee_0033b964(value, value2);
  }
  return result;
}
