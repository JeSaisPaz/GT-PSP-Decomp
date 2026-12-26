/* GT PSP EBOOT 0x002333a4 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002333a4(u32 *object, u32 value2, s32 value3, s32 value4)
{
  GenFrame_002333a4 frame;
  void *handle;
  void *handle2;
  s32 state;
  if (1 < value3)
  {
    gen_callee_ec58b1_00268410(&frame.f_30, value4);
    gen_callee_ec58b1_00268410(frame.f_2c, value4 + 4);
    gen_callee_4b46d7_00232fd0(&frame.f_3c, value2);
    state = frame.f_30;
    if (frame.f_3c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a90cc);
      state = frame.f_30;
    }
    if (state == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9114);
    }
    handle = gen_callee_d74dee_00267f80(state);
    if (frame.f_2c[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9114);
    }
    handle2 = gen_callee_d74dee_00267f80(frame.f_2c[0]);
    gen_callee_3d1d61_0023313c(&frame.f_38, frame.f_3c, handle, handle2);
    gen_callee_90caa8_002692d4(&frame.f_34, &frame.f_38);
    if (object != (&frame.f_34))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_34);
    }
    gen_callee_3403e7_002579ec(&frame.f_34);
    if (((GT_LOAD_P(u8, frame.f_38) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_38) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_38) + (-0xc), frame.f_40);
    }
    gen_callee_5725f3_002579ec(&frame.f_3c);
    gen_callee_5725f3_002579ec(frame.f_2c);
    gen_callee_5725f3_002579ec(&frame.f_30);
  }
  return;
}
