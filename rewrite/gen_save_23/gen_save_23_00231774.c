/* GT PSP EBOOT 0x00231774 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00231774(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_00231774 frame;
  (void) value;
  if (0 < value3)
  {
    gen_callee_f3d7f4_002369d0(frame.f_1c, value4);
    gen_callee_1fdf6a_002314ec(&frame.f_20, value2);
    if (GT_LOAD_P(u8, frame.f_20) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8f04);
    }
    if (((void *) (GT_LOAD_P(u8, frame.f_20) + 0x1c)) != frame.f_1c)
    {
      gen_callee_421647_00257ad8(GT_LOAD_P(u8, frame.f_20) + 0x1c, frame.f_1c[0]);
    }
    gen_callee_3403e7_002579ec(&frame.f_20);
    gen_callee_3403e7_002579ec(frame.f_1c);
  }
  return;
}
