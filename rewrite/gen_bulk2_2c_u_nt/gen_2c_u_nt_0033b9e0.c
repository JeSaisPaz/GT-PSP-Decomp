/* GT PSP EBOOT 0x0033b9e0 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

u32 gen_2c_u_nt_0033b9e0(void *value, void *value2)
{
  s32 state;
  u32 result;
  state = gen_callee_0033b910(gt_u32_from_ptr(value));
  if (state == 0)
  {
    state = gen_callee3_00332170(value, value2, 0x10);
    result = (u32) (state == 0);
  }
  else
  {
    result = gen_callee2_0033b964(value, value2);
  }
  return result;
}
