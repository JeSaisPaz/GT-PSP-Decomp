/* GT PSP EBOOT 0x003118bc - leaf helper */
#include "gen_bulk2_2c_k.h"

s32 gen_2c_k_003118bc(u32 value, u32 value2)
{
  GenFrame_003118bc frame;
  s32 state;
  state = 0;
  do
  {
    if (value2 == 0)
    {
      return state;
    }
    frame.f_1c = 0x800;
    if (value2 < 0x801)
    {
      frame.f_1c = value2;
    }
    value2 = value2 - frame.f_1c;
    GT_STORE_P(frame.f_20 , gen_arru8_0054c900);
    state = gen_callee_00308650(value, &frame.f_20);
  }
  while ((-1) < state);
  return state;
}
