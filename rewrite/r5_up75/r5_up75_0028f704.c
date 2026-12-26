/* GT PSP EBOOT 0x0028f704 - leaf helper */
#include "r5_up75.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up75_0028f704(GenObj_up75_arg0_87dd4f *value)
{
  GenFrame_0028f704 frame;
  gen_callee_d4a319_00272aa0(frame.f_2c);
  if ((((void *) value) + 0x1c) != frame.f_2c)
  {
    gen_callee_421647_00257ad8(((void *) value) + 0x1c, frame.f_2c[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_2c);
  gen_callee_2409fa_00290ce8(&frame.f_30);
  if ((((void *) value) + 0x20) != (&frame.f_30))
  {
    gen_callee_a4acde_00257ad8(((void *) value) + 0x20, frame.f_30);
  }
  gen_callee_3403e7_002579ec(&frame.f_30);
  value->f_24 = 0;
  return;
}
