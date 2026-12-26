/* GT PSP EBOOT 0x0022d244 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_fn_02x_02x_02x_02x_02x_02x_0022d244(u32 *object, s32 value2, GenObj_save_22_arg2_f5bd34 *object3)
{
  GenFrame_0022d244 frame;
  s32 state;
  u8 *handle;
  s32 state2;
  GenObj_save_22_0022d244_ptr2 *entry;
  u32 *handle2;
  u32 lo;
  u32 hi;
  u32 mixed;
  state2 = 0;
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_22_0022d244_ptr2, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8844);
      state2 = 0;
    }
    else
    {
      (void) state2;
    }
    state2 = GT_LOAD_FN(GenVfn_0022d244_1, GT_LOAD_P(GenVt_0022d244_ptr2, entry->f_0)->f_30)(entry);
  }
  handle = &frame.f_34;
  frame.f_34 = 0;
  frame.f_33 = 0;
  frame.f_32 = 0;
  frame.f_31 = 0;
  frame.f_30 = 0;
  frame.f_2f = 0;
  state = gen_callee_8a2027_0032dc14(gen_arru8_00565170, handle, 6);
  if (state == 0)
  {
    if (state2 == 0)
    {
      gen_callee_fedb89_00381eb8(&frame.f_4c, gen_arru8_0048a67c, &frame.f_4e);
      gen_callee_90caa8_002692d4(&frame.f_48, &frame.f_4c);
      if (object != (&frame.f_48))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_48);
      }
      gen_callee_3403e7_002579ec(&frame.f_48);
      if ((GT_LOAD_P(u8, frame.f_4c) + (-0xc)) == gen_arru8_00570fd0)
      {
        return;
      }
      state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_4c) + (-4), 0xffffffff);
      if (state2 < 1)
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_4c) + (-0xc), &frame.f_50);
        return;
      }
      return;
    }
    handle2 = &frame.f_44;
    gen_callee_e90c9d_00259ee8(handle2, 0, 0, 0);
    if (object != handle2)
    {
      gen_callee_a4acde_00257ad8(object, frame.f_44);
    }
  }
  else
  {
    if (state2 == 0)
    {
      gen_callee_65709b_00332018(frame.f_2e, 0, 0x12);
      gen_callee_fbae86_0033367c(frame.f_2e, 0x12, gen_str_004a8968, frame.f_34, frame.f_33, frame.f_32, frame.f_31, frame.f_30, frame.f_2f);
      gen_callee_fedb89_00381eb8(&frame.f_40, frame.f_2e, &frame.f_4d);
      gen_callee_90caa8_002692d4(&frame.f_3c, &frame.f_40);
      if (object != (&frame.f_3c))
      {
        gen_callee_a4acde_00257ad8(object, frame.f_3c);
      }
      gen_callee_3403e7_002579ec(&frame.f_3c);
      if ((GT_LOAD_P(u8, frame.f_40) + (-0xc)) == gen_arru8_00570fd0)
      {
        return;
      }
      state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_40) + (-4), 0xffffffff);
      if (state2 < 1)
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_40) + (-0xc), &frame.f_4f);
        return;
      }
      return;
    }
    lo = 0;
    hi = 0;
    do
    {
      /* six address bytes shifted into a 64-bit value, one extra byte left of the last */
      mixed = lo | *handle;
      hi = (hi << 8) | (mixed >> 24);
      lo = mixed << 8;
      handle = handle + 1;
    }
    while (handle != frame.f_2e);
    handle2 = &frame.f_38;
    gen_callee_e90c9d_00259ee8(handle2, 0, lo, hi);
    if (object != handle2)
    {
      gen_callee_a4acde_00257ad8(object, frame.f_38);
    }
  }
  gen_callee_3403e7_002579ec(handle2);
  return;
}
