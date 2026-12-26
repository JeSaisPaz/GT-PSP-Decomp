/* GT PSP EBOOT 0x00040c88 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mgadgetcondition_00040c88(u8 *object, void *object2)
{
  (void) object2;
  GenFrame_00040c88 frame;
  void *handle;
  u32 result;
  gen_callee_95e424_000407e8(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00498948);
  }
  handle = gen_callee_73bae4_00040634(frame.f_1c[0]);
  gen_callee_5725f3_002579ec(frame.f_1c);
  result = gen_callee_5b4650_0008fd14(handle);
  gen_callee_be5e01_00281b1c(&frame.f_20, result);
  if (((void *) object) != (&frame.f_20))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_20);
  }
  return gen_callee_3403e7_002579ec(&frame.f_20);
}
