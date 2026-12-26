/* GT PSP EBOOT 0x00238f34 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mmonitor_00238f34(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_00238f34 frame;
  gen_callee_a4183a_00238d78(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9754);
  }
  gen_callee_056b8d_00330b2c(frame.f_20[0] + 0x14);
  return gen_callee_5725f3_002579ec(frame.f_20);
}
