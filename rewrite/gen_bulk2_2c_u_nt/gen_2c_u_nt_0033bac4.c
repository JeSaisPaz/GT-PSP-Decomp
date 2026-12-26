/* GT PSP EBOOT 0x0033bac4 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

u32 gen_2c_u_nt_0033bac4(u32 value, s32 value2)
{
  GenFrame_0033bac4 frame;
  s32 state;
  u32 result;
  if (value2 != 0)
  {
    state = gen_callee_0033b910(value);
    if (state != 0)
    {
      gen_callee_0033ba98(frame.f_2c);
      result = gen_callee3_0033b964(value, frame.f_2c);
      return result;
    }
  }
  return 0;
}
