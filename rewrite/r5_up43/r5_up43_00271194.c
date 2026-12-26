/* GT PSP EBOOT 0x00271194 - leaf helper */
#include "r5_up43.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up43_00271194(s32 value, u32 *object2, u32 value3, u32 value4)
{
  GenFrame_00271194 frame;
  gen_callee_51057c_0025eab8(frame.f_28);
  if (frame.f_28[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004acd10);
  }
  gen_callee_d4a319_00272aa0(frame.f_30);
  gen_callee_faf9d6_00260008(&frame.f_2c, frame.f_28[0], value + 0x14, frame.f_30, value3, value4);
  if (object2 != (&frame.f_2c))
  {
    gen_callee_a4acde_00257ad8(object2, frame.f_2c);
  }
  gen_callee_3403e7_002579ec(&frame.f_2c);
  gen_callee_3403e7_002579ec(frame.f_30);
  return gen_callee_5725f3_002579ec(frame.f_28);
}
