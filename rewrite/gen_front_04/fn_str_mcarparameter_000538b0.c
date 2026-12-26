/* GT PSP EBOOT 0x000538b0 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarparameter_000538b0(u8 *object, void *object2)
{
  (void) object2;
  GenFrame_000538b0 frame;
  void *handle;
  u32 result;
  u32 result2;
  gen_callee_cc26a2_000507c4(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a188);
  }
  handle = gen_callee_18f7a7_00050678(frame.f_1c[0]);
  result = gen_callee_0f3355_000a2608(handle);
  gen_callee_5725f3_002579ec(frame.f_1c);
  result2 = gen_callee_a2f2e3_0012e598(result);
  gen_callee_7fbf53_00293a6c(&frame.f_20, result2);
  if (((void *) object) != (&frame.f_20))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_20);
  }
  return gen_callee_3403e7_002579ec(&frame.f_20);
}
