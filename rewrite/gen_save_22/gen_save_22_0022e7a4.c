/* GT PSP EBOOT 0x0022e7a4 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022e7a4(u32 *object, void *object2)
{
  GenFrame_0022e7a4 frame;
  gen_callee_57457a_0022e598(&frame.f_20, object2);
  if (frame.f_20 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_arru8_004a8ba8);
  }
  gen_callee_c10994_0023cc24(frame.f_1c, frame.f_20 + 0x14);
  if (object != frame.f_1c)
  {
    gen_callee_421647_00257ad8(object, frame.f_1c[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_1c);
  return gen_callee_5725f3_002579ec(&frame.f_20);
}
