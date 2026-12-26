/* GT PSP EBOOT 0x002d43b8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_s_s_d_s_002d43b8(u32 value, s32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  GenFrame_002d43b8 frame;
  s32 offset;
  frame.f_10 = value5;
  frame.f_c = value6;
  frame.f_8 = value7;
  frame.f_4 = value8;
  offset = gen_callee_13db05_003789e4(value2, 0x2f);
  if (offset != 0)
  {
    value2 = offset + 1;
  }
  gen_callee_39f072_00333640(frame.f_830, gen_str_0048c84c, value, value2, value3, value4);
  gen_callee_82c333_003333ec(frame.f_430, frame.f_830, &frame.f_10);
  gen_callee_9dedc2_002d4464(frame.f_430);
  return;
}
