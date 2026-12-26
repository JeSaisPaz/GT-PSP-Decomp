/* GT PSP EBOOT 0x0022cdac - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022cdac(u32 *object)
{
  GenFrame_0022cdac frame;
  s32 state;
  state = gen_callee_b95b9d_0032d950(gen_arru8_00565170, frame.f_20);
  if (state == 0)
  {
    gen_callee_be5e01_00281b1c(&frame.f_1c, 0);
    if (object != (&frame.f_1c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_1c);
    }
    return gen_callee_3403e7_002579ec(&frame.f_1c);
  }
  else
  {
    gen_callee_be5e01_00281b1c(frame.f_18, frame.f_20[0]);
    if (object != frame.f_18)
    {
      gen_callee_421647_00257ad8(object, frame.f_18[0]);
    }
    return gen_callee_3403e7_002579ec(frame.f_18);
  }
}
