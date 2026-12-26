/* GT PSP EBOOT 0x000017f8 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_gtengine_000017f8(void)
{
  GenFrame_000017f8 frame;
  s32 state;
  s32 state2;
  gen_callee_00299d14(frame.f_2c);
  state = frame.f_2c[0];
  if (frame.f_2c[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00493d2c);
  }
  gen_callee2_00381eb8(&frame.f_30, gen_str_00493d34, &frame.f_45);
  gen_calleefix1_00298b38(state, &frame.f_30, gen_func_002282b4);
  if ((GT_LOAD_P(u8, frame.f_30) + (-0xc)) != gen_arru8_00570fd0)
  {
    state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_30) + (-4), 0xffffffff);
    if (state < 1)
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_30) + (-0xc), &frame.f_4b);
    }
  }
  state = frame.f_2c[0];
  if (frame.f_2c[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00493d2c);
  }
  gen_callee2_00381eb8(&frame.f_34, gen_str_00493d3c, &frame.f_46);
  gen_calleefix1_00298b38(state, &frame.f_34, gen_func_00216c08);
  if ((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0)
  {
    state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff);
    if (state < 1)
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_4c);
    }
  }
  state = frame.f_2c[0];
  if (frame.f_2c[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00493d2c);
  }
  gen_callee2_00381eb8(&frame.f_38, gen_arru8_00493d44, &frame.f_47);
  gen_callee_00298b38(state, &frame.f_38, gt_u32_from_ptr((const void *)gen_func_001605c4));
  if ((GT_LOAD_P(u8, frame.f_38) + (-0xc)) != gen_arru8_00570fd0)
  {
    state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_38) + (-4), 0xffffffff);
    if (state < 1)
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_38) + (-0xc), &frame.f_4d);
    }
  }
  state = frame.f_2c[0];
  if (frame.f_2c[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00493d2c);
  }
  gen_callee2_00381eb8(&frame.f_3c, gen_str_00493d4c, &frame.f_48);
  gen_callee_00298b38(state, &frame.f_3c, gt_u32_from_ptr((const void *)gen_func_000135b8));
  if ((GT_LOAD_P(u8, frame.f_3c) + (-0xc)) != gen_arru8_00570fd0)
  {
    state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff);
    if (state < 1)
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_3c) + (-0xc), &frame.f_4e);
    }
  }
  state = frame.f_2c[0];
  if (frame.f_2c[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00493d2c);
  }
  gen_callee2_00381eb8(&frame.f_40, gen_str_00493d58, &frame.f_49);
  gen_calleefix1_00298b38(state, &frame.f_40, gen_func_00005650);
  state = frame.f_2c[0];
  if ((GT_LOAD_P(u8, frame.f_40) + (-0xc)) != gen_arru8_00570fd0)
  {
    state2 = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_40) + (-4), 0xffffffff);
    state = frame.f_2c[0];
    if (state2 < 1)
    {
      gen_callee_0038142c(GT_LOAD_P(u8, frame.f_40) + (-0xc), &frame.f_4f);
      state = frame.f_2c[0];
    }
  }
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_00493d2c);
  }
  gen_callee2_00381eb8(&frame.f_44, gen_str_00493d60, &frame.f_4a);
  gen_calleefix1_00298b38(state, &frame.f_44, gen_func_00001d60);
  if (((GT_LOAD_P(u8, frame.f_44) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_44) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_44) + (-0xc), &frame.f_50);
  }
  gen_callee_002579ec(frame.f_2c);
  return;
}
