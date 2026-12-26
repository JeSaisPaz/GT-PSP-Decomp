/* GT PSP EBOOT 0x0028e12c - leaf helper */
#include "r5_up39.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up39_0028e12c(void)
{
  GenFrame_0028e12c frame;
  gen_callee_d6fdf3_00299d14(&frame.f_20);
  if (frame.f_20 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004adf14);
  }
  gen_callee_c496c5_002980a8(frame.f_1c, frame.f_20, 1);
  gen_callee_5725f3_002579ec(&frame.f_20);
  gen_callee_3403e7_002579ec(frame.f_1c);
  return frame.f_1c[0];
}
