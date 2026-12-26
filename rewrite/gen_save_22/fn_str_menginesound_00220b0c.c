/* GT PSP EBOOT 0x00220b0c - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_menginesound_00220b0c(u32 *object, u32 value2)
{
  GenFrame_00220b0c frame;
  gen_callee_bfce32_00294a70(frame.f_1c);
  gen_callee_72c7be_0021fc8c(&frame.f_20, value2);
  if (frame.f_20 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a6ce0);
  }
  gen_callee_7e255b_00220b04(frame.f_20, frame.f_1c);
  gen_callee_5725f3_002579ec(&frame.f_20);
  if (object != frame.f_1c)
  {
    gen_callee_421647_00257ad8(object, frame.f_1c[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_1c);
}
