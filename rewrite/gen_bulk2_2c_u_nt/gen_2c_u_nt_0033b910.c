/* GT PSP EBOOT 0x0033b910 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

u32 gen_2c_u_nt_0033b910(s32 value)
{
  GenFrame_0033b910 frame;
  s32 state;
  frame.f_20 = 0;
  frame.f_1c = 0;
  state = gen_callee_00332170(gt_ptr_from_u32((u32)(value + 0x10)), &frame.f_20, 6);
  return (u8) (state != 0);
}
