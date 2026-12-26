/* GT PSP EBOOT 0x00236bf4 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00236bf4(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_00236bf4 frame;
  gen_callee_f12bff_002369d0(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9544);
  }
  gen_callee_8f79d1_002366fc(frame.f_20[0]);
  return gen_callee_5725f3_002579ec(frame.f_20);
}
