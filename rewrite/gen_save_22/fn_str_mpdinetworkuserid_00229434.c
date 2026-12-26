/* GT PSP EBOOT 0x00229434 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mpdinetworkuserid_00229434(u32 *object, u32 value2)
{
  GenFrame_00229434 frame;
  u32 result;
  u32 result2;
  u32 result3;
  result = gen_callee_c3ba9f_0030579c();
  gen_callee_5cc72d_00229338(&frame.f_30, value2);
  if (frame.f_30 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a82a8);
  }
  result2 = gen_callee_b50ebb_002291b8(frame.f_30);
  result3 = gen_callee_b7113f_00306034(result, result2);
  gen_callee_7fbf53_00293a6c(frame.f_2c, result3);
  if (object != frame.f_2c)
  {
    gen_callee_421647_00257ad8(object, frame.f_2c[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_2c);
  return gen_callee_5725f3_002579ec(&frame.f_30);
}
