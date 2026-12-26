/* GT PSP EBOOT 0x00278194 - leaf helper */
#include "r5_up48.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up48_00278194(u32 value, u32 value2)
{
  GenFrame_00278194 frame;
  u32 result;
  gen_callee_d6fdf3_00299d14(&frame.f_2c);
  frame.f_30 = value;
  gen_callee_197cb6_002780e0(frame.f_28, &frame.f_30);
  if (frame.f_2c == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004ad348);
  }
  result = gen_callee_d52701_00299890(frame.f_2c, value2, frame.f_28);
  gen_callee_3403e7_002579ec(frame.f_28);
  gen_callee_5725f3_002579ec(&frame.f_2c);
  return result;
}
