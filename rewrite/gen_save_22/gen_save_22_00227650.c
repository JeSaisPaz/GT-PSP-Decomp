/* GT PSP EBOOT 0x00227650 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_00227650(u8 *object)
{
  GenFrame_00227650 frame;
  s32 state;
  state = gen_callee_f67b8f_0032d9fc(gen_arru8_00565170);
  gen_callee_7fbf53_00293a6c(frame.f_20, state == 1);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
