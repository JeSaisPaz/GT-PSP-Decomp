/* GT PSP EBOOT 0x00231694 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00231694(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_00231694 frame;
  gen_callee_6a1dc6_002314ec(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8f04);
  }
  gen_callee_746df7_0023133c(frame.f_20[0]);
  return gen_callee_5725f3_002579ec(frame.f_20);
}
