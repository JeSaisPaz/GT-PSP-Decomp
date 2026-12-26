/* GT PSP EBOOT 0x0004d390 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarparameter_0004d390(u32 *object, void *object2)
{
  (void) object2;
  GenFrame_0004d390 frame;
  void *handle;
  u32 result;
  gen_callee_cc26a2_000507c4(&frame.f_20, object2);
  if (frame.f_20 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004993bc);
  }
  handle = gen_callee_c5c541_00050678(frame.f_20);
  result = gen_callee_75cd1d_000a1a90(handle);
  gen_callee_be5e01_00281b1c(frame.f_1c, result);
  if (object != frame.f_1c)
  {
    gen_callee_421647_00257ad8(object, frame.f_1c[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_1c);
  return gen_callee_5725f3_002579ec(&frame.f_20);
}
