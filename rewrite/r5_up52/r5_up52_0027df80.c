/* GT PSP EBOOT 0x0027df80 - leaf helper */
#include "r5_up52.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up52_0027df80(GenObj_up52_arg0_40e6c5 *source, void *input)
{
  GenFrame_0027df80 frame;
  callee_056db3_0027d8a0(frame.f_1c, source, input);
  if (frame.f_1c[0] != 0)
  {
    callee_0042573c(((void *) source) + 0x14, frame.f_1c);
    if (source->f_28 == 0)
    {
      callee_d4a319_00272aa0(&frame.f_20);
      if ((((void *) source) + 0x30) != (&frame.f_20))
      {
        callee_a4acde_00257ad8(((void *) source) + 0x30, frame.f_20);
      }
      callee_3403e7_002579ec(&frame.f_20);
    }
  }
  callee_5725f3_002579ec(frame.f_1c);
  return;
}
