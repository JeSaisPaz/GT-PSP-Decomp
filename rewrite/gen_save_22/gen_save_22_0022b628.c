/* GT PSP EBOOT 0x0022b628 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022b628(u8 *object)
{
  GenFrame_0022b628 frame;
  s32 state;
  gen_callee_796db1_00305f98(frame.f_3c);
  state = gen_callee_94e47a_00305528(gen_data_004f2648, frame.f_3c);
  if (state != 0)
  {
    gen_callee_dae355_00229ce0(&frame.f_40, frame.f_3c);
    if (((void *) object) != (&frame.f_40))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_40);
    }
    gen_callee_3403e7_002579ec(&frame.f_40);
  }
  gen_callee_0bd1c5_00305290(frame.f_3c);
  return;
}
