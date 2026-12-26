/* GT PSP EBOOT 0x00052e5c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarparameter_00052e5c(u8 *object, void *object2)
{
  (void) object2;
  GenFrame_00052e5c frame;
  u32 result;
  float fvalue;
  gen_callee_cc26a2_000507c4(frame.f_2c, object2);
  if (frame.f_2c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a188);
  }
  result = gen_callee_1cee91_00050678(frame.f_2c[0]);
  fvalue = gen_callee_506c45_000a1aa0(result);
  gen_callee_5725f3_002579ec(frame.f_2c);
  gen_callee_b1b8e1_00283eec(&frame.f_30, fvalue);
  if (((void *) object) != (&frame.f_30))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_30);
  }
  return gen_callee_3403e7_002579ec(&frame.f_30);
}
