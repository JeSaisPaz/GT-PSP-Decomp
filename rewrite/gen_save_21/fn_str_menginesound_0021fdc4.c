/* GT PSP EBOOT 0x0021fdc4 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_menginesound_0021fdc4(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_0021fdc4 frame;
  gen_callee_3864d9_0021fc8c(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a6ce0);
  }
  gen_callee_2ed3c0_0021fba0(frame.f_20[0]);
  return gen_callee_5725f3_002579ec(frame.f_20);
}
