/* GT PSP EBOOT 0x00050a78 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarparameter_00050a78(u32 value1, void *object2)
{
  (void) object2;
  (void) value1;
  GenFrame_00050a78 frame;
  u32 result;
  gen_callee_cc26a2_000507c4(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a188);
  }
  result = gen_callee_1cee91_00050678(frame.f_20[0]);
  gen_callee_541d09_000a1e54(result);
  return gen_callee_5725f3_002579ec(frame.f_20);
}
