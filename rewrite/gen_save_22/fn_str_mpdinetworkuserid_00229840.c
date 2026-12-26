/* GT PSP EBOOT 0x00229840 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mpdinetworkuserid_00229840(u32 *object, void *object2)
{
  (void) object2;
  GenFrame_00229840 frame;
  u32 result;
  s32 state;
  u32 result2;
  gen_callee_b7dd07_00229338(&frame.f_2c, object2);
  if (frame.f_2c == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a82a8);
  }
  result = gen_callee_b50ebb_002291b8(frame.f_2c);
  result2 = gen_callee_bf69a9_00305658(result);
  gen_callee_d63559_00381eb8(&frame.f_28, result2, frame.f_2f);
  gen_callee_90caa8_002692d4(&frame.f_24, &frame.f_28);
  if (object != (&frame.f_24))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_24);
  }
  gen_callee_3403e7_002579ec(&frame.f_24);
  if (((GT_LOAD_P(u8, frame.f_28) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_28) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_28) + (-0xc), &frame.f_30);
  }
  return gen_callee_5725f3_002579ec(&frame.f_2c);
}
