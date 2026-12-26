/* GT PSP EBOOT 0x0023d348 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_save_23_0023d348(void *value, u32 value2, void *object3)
{
  GenFrame_0023d348 frame;
  gen_callee_cea6ab_0023d01c(frame.f_20, value2, object3);
  if (frame.f_20[0] == 0)
  {
    gen_callee_b8a9c6_0023cc14(value, gen_arrs32_004f2ed8);
  }
  else
  {
    gen_callee_4abda2_0023d258(value, frame.f_20[0], 0);
  }
  gen_callee_5725f3_002579ec(frame.f_20);
  return value;
}
