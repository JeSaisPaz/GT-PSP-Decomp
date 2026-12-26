/* GT PSP EBOOT 0x000539e8 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarparameter_000539e8(u32 *object, void *object2)
{
  (void) object2;
  GenFrame_000539e8 frame;
  void *handle;
  float fvalue;
  gen_callee_cc26a2_000507c4(&frame.f_20, object2);
  if (frame.f_20 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a188);
  }
  handle = gen_callee_c5c541_00050678(frame.f_20);
  fvalue = gen_callee_211904_000a1ae4(handle);
  gen_callee_b1b8e1_00283eec(frame.f_1c, fvalue);
  if (object != frame.f_1c)
  {
    gen_callee_421647_00257ad8(object, frame.f_1c[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_1c);
  return gen_callee_5725f3_002579ec(&frame.f_20);
}
