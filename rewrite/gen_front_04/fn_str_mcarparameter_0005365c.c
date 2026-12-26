/* GT PSP EBOOT 0x0005365c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarparameter_0005365c(u8 *object, void *object2)
{
  (void) object2;
  GenFrame_0005365c frame;
  void *handle;
  s32 result;
  gen_callee_cc26a2_000507c4(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a188);
  }
  handle = gen_callee_18f7a7_00050678(frame.f_1c[0]);
  gen_callee_5725f3_002579ec(frame.f_1c);
  result = gen_callee_8468f8_000a3618(handle);
  gen_callee_b1b8e1_00283eec(&frame.f_20, GenMulF((float) result, 0.0001f));
  if (((void *) object) != (&frame.f_20))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_20);
  }
  return gen_callee_3403e7_002579ec(&frame.f_20);
}
