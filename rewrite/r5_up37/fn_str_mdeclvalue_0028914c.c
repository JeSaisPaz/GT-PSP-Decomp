/* GT PSP EBOOT 0x0028914c - leaf helper */
#include "r5_up37.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 fn_str_mdeclvalue_0028914c(u32 source, void *input)
{
  GenFrame_0028914c frame;
  callee_00288e2c(&frame.f_20, source, input);
  if (frame.f_20 != 0)
  {
    callee_002aa358(frame.f_1c, frame.f_20);
    if (frame.f_1c[0] != 0)
    {
      if (frame.f_20 == 0)
      {
        callee_c7890d_00257b7c(gen_str_004add60);
      }
      callee_2f40d4_002aa5f0(frame.f_1c[0], frame.f_20 + 0x10);
    }
    callee_5725f3_002579ec(frame.f_1c);
  }
  return callee_5725f3_002579ec(&frame.f_20);
}
