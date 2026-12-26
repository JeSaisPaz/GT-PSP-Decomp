/* GT PSP EBOOT 0x0023b7ac - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mgameport_0023b7ac(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_0023b7ac frame;
  gen_callee_cc64b2_0023b76c(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9a50);
  }
  gen_callee_0638f8_0023ac10(frame.f_20[0]);
  return gen_callee_5725f3_002579ec(frame.f_20);
}
