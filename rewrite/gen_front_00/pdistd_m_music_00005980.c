/* GT PSP EBOOT 0x00005980 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 pdistd_m_music_00005980(void)
{
  GenFrame_00005980 frame;
  void *handle;
  s32 state;
  gen_callee_00299d14(&frame.f_38);
  if (frame.f_38 == 0)
  {
    gen_callee_00257b7c(gen_str_0049418c);
  }
  handle = gen_callee2_00297d30(frame.f_38);
  gen_callee_002780f0(&frame.f_34, handle);
  gen_callee_002579ec(&frame.f_38);
  gen_callee_002780d8(&frame.f_30, gen_arrs32_004f2ed8);
  if (frame.f_34 == 0)
  {
    gen_callee_00257b7c(gen_str_00494194);
  }
  gen_callee2_00381eb8(&frame.f_3c, gen_str_0049419c, frame.f_3f);
  gen_callee_00272724(frame.f_2c, &frame.f_3c);
  gen_calleefix1_00279cd8(gt_ptr_from_u32(frame.f_34), &frame.f_30, frame.f_2c);
  gen_callee_00271a88(frame.f_2c);
  if (((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_40);
  }
  if (frame.f_30 == 0)
  {
    gen_callee_00257b7c(gen_str_004941ac);
  }
  gen_calleefix1_00383108(frame.f_30, gen_str_004941b4, gen_func_000058ac);
  gen_callee_002579ec(&frame.f_30);
  return gen_callee_002579ec(&frame.f_34);
}
