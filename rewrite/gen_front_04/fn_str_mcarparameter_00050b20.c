/* GT PSP EBOOT 0x00050b20 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarparameter_00050b20(u32 value1, void *object2)
{
  (void) object2;
  (void) value1;
  GenFrame_00050b20 frame;
  void *handle;
  gen_callee_cc26a2_000507c4(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a188);
  }
  handle = gen_callee_18f7a7_00050678(frame.f_20[0]);
  gen_callee_2a2beb_000a227c(handle);
  return gen_callee_5725f3_002579ec(frame.f_20);
}
