/* GT PSP EBOOT 0x00051b74 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mcarparameter_00051b74(u32 *object, void *object2)
{
  (void) object2;
  GenFrame_00051b74 frame;
  void *handle;
  s32 state;
  u32 result;
  gen_callee_cc26a2_000507c4(&frame.f_24, object2);
  if (frame.f_24 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a188);
  }
  handle = gen_callee_c5c541_00050678(frame.f_24);
  gen_callee_5725f3_002579ec(&frame.f_24);
  result = gen_callee_9274b8_000a2184(handle);
  gen_callee_d63559_00381eb8(&frame.f_2c, result, frame.f_2f);
  gen_callee_90caa8_002692d4(&frame.f_28, &frame.f_2c);
  if (object != (&frame.f_28))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_28);
  }
  gen_callee_3403e7_002579ec(&frame.f_28);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  return;
}
