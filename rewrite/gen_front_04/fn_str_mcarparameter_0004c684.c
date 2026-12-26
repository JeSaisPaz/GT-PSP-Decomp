/* GT PSP EBOOT 0x0004c684 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarparameter_0004c684(u32 *object, void *object2)
{
  (void) object2;
  GenFrame_0004c684 frame;
  u32 result;
  u32 result2;
  u32 result3;
  gen_callee_cc26a2_000507c4(&frame.f_30, object2);
  if (frame.f_30 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004993bc);
  }
  result = gen_callee_965f2e_00050678(frame.f_30);
  gen_callee_5725f3_002579ec(&frame.f_30);
  result2 = gen_callee_ca8dfd_000a2c68(result);
  result3 = gen_callee_483130_003275e0(result2);
  gen_callee_a99b3a_000a348c(result, result3, result2);
  gen_callee_f126fe_00240d9c(frame.f_2c, result3, result2, 1);
  if (object != frame.f_2c)
  {
    gen_callee_421647_00257ad8(object, frame.f_2c[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_2c);
}
