/* GT PSP EBOOT 0x00052d40 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcarparameter_00052d40(u32 *object, void *object2)
{
  (void) object2;
  GenFrame_00052d40 frame;
  void *handle;
  s32 state;
  u32 result;
  gen_callee_cc26a2_000507c4(&frame.f_a4, object2);
  if (frame.f_a4 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a188);
  }
  handle = gen_callee_c5c541_00050678(frame.f_a4);
  result = gen_callee_75cd1d_000a1a90(handle);
  gen_callee_4a2c5c_0033367c(frame.f_a0, 0x80, gen_arru8_0049a518, result, gen_arru8_0049a52c);
  gen_callee_5725f3_002579ec(&frame.f_a4);
  gen_callee_fedb89_00381eb8(&frame.f_ac, frame.f_a0, frame.f_af);
  gen_callee_90caa8_002692d4(&frame.f_a8, &frame.f_ac);
  if (object != (&frame.f_a8))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_a8);
  }
  gen_callee_3403e7_002579ec(&frame.f_a8);
  if (((GT_LOAD_P(u8, frame.f_ac) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_ac) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_ac) + (-0xc), &frame.f_b0);
  }
  return;
}
