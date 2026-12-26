/* GT PSP EBOOT 0x00226bf0 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00226bf0(u32 *object)
{
  GenFrame_00226bf0 frame;
  s32 state;
  gen_callee_7fc6f1_002c8220(frame.f_18);
  state = gen_callee_95f383_002c7ff0(frame.f_18);
  if (state == 0)
  {
    gen_callee_8e2b11_00293a6c(&frame.f_1c, 0);
    if (object != (&frame.f_1c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_1c);
    }
    gen_callee_3403e7_002579ec(&frame.f_1c);
    gen_callee_025765_002c80f4(frame.f_18);
  }
  else
  {
    gen_callee_44e7a6_00226a84(frame.f_18, 0);
    gen_callee_7fbf53_00293a6c(&frame.f_20, 1);
    if (object != (&frame.f_20))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_20);
    }
    gen_callee_3403e7_002579ec(&frame.f_20);
    gen_callee_025765_002c80f4(frame.f_18);
  }
  return;
}
