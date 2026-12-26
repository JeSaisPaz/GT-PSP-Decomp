/* GT PSP EBOOT 0x002276f4 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_groupname_002276f4(u32 *object)
{
  GenFrame_002276f4 frame;
  s32 state;
  u32 *handle;
  state = gen_callee_99b28b_0032e138(gen_arru8_00565170, &frame.f_34);
  if (state != 0)
  {
    gen_callee_5d08f7_00267a44(frame.f_38);
    handle = gen_callee_b63ae2_00267be8(frame.f_38, gen_str_004a8004);
    gen_callee_be5e01_00281b1c(&frame.f_3c, frame.f_34);
    if (handle != (&frame.f_3c))
    {
      gen_callee_a4acde_00257ad8(handle, frame.f_3c);
    }
    gen_callee_3403e7_002579ec(&frame.f_3c);
    handle = gen_callee_b63ae2_00267be8(frame.f_38, gen_str_004a800c);
    gen_callee_fedb89_00381eb8(&frame.f_44, frame.f_30, frame.f_4f);
    gen_callee_90caa8_002692d4(&frame.f_40, &frame.f_44);
    if (handle != (&frame.f_40))
    {
      gen_callee_a4acde_00257ad8(handle, frame.f_40);
    }
    gen_callee_3403e7_002579ec(&frame.f_40);
    if (((GT_LOAD_P(u8, frame.f_44) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_44) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_44) + (-0xc), &frame.f_50);
    }
    handle = gen_callee_b63ae2_00267be8(frame.f_38, gen_str_004a8018);
    gen_callee_bf8b5e_002910d0(&frame.f_48, frame.f_28, 6, 0x10);
    if (handle != (&frame.f_48))
    {
      gen_callee_a4acde_00257ad8(handle, frame.f_48);
    }
    gen_callee_3403e7_002579ec(&frame.f_48);
    gen_callee_0ea806_00272abc(&frame.f_4c, frame.f_38);
    if (object != (&frame.f_4c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_4c);
    }
    gen_callee_3403e7_002579ec(&frame.f_4c);
    gen_callee_3403e7_002579ec(frame.f_38);
  }
  return;
}
