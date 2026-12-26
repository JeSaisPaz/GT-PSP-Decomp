/* GT PSP EBOOT 0x00049d14 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcardriverparameter_00049d14(u8 *object, void *object2)
{
  (void) object2;
  GenFrame_00049d14 frame;
  void *handle;
  u32 result;
  gen_callee_233c0a_00049660(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00499198);
  }
  handle = gen_callee_082a60_000493d8(frame.f_1c[0]);
  gen_callee_5725f3_002579ec(frame.f_1c);
  result = gen_callee_30bea0_0009379c(handle);
  gen_callee_be5e01_00281b1c(&frame.f_20, result);
  if (((void *) object) != (&frame.f_20))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_20);
  }
  return gen_callee_3403e7_002579ec(&frame.f_20);
}
