/* GT PSP EBOOT 0x00005740 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mmanager_00005740(u32 value)
{
  GenFrame_00005740 frame;
  s32 result;
  u32 result2;
  s32 result3;
  frame.f_38 = value;
  gen_callee_0023690c(&frame.f_34, &frame.f_38);
  result = frame.f_34;
  if (frame.f_34 == 0)
  {
    gen_callee_00257b7c(gen_str_00494178);
  }
  gen_callee_002367e4(frame.f_30, result);
  result3 = frame.f_34;
  if (frame.f_34 == 0)
  {
    gen_callee_00257b7c(gen_str_00494178);
  }
  gen_callee_00236810(frame.f_2c, result3);
  gen_callee2_0023690c(frame.f_28, gen_arrs32_004f2ed8);
  if (frame.f_34 == 0)
  {
    gen_callee_00257b7c(gen_str_00494178);
  }
  gen_callee_00237330(frame.f_34, 0, 0, frame.f_28, frame.f_28);
  gen_callee_001c5c34(&frame.f_3c);
  if (frame.f_3c == 0)
  {
    gen_callee_00257b7c(gen_str_00494180);
  }
  result2 = gen_callee_001c0fd4(frame.f_3c);
  gen_callee_001ed3e8(frame.f_40, frame.f_30, 1, frame.f_2c);
  gen_callee_0017383c(result2, frame.f_40);
  gen_callee2_002579ec(frame.f_40);
  gen_callee_002579ec(&frame.f_3c);
  gen_callee2_002579ec(frame.f_28);
  gen_callee2_002579ec(frame.f_2c);
  gen_callee2_002579ec(frame.f_30);
  return gen_callee_002579ec(&frame.f_34);
}
