/* GT PSP EBOOT 0x00054958 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarobject_00054958(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_00054958 frame;
  gen_callee_ae1e5f_00054830(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a5d0);
  }
  return gen_callee_5725f3_002579ec(frame.f_20);
}
