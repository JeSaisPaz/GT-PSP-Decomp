/* GT PSP EBOOT 0x00077060 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00077060(GenObj_front_06_arg0_c7f3b2 *value)
{
  GenFrame_00077060 frame;
  gen_callee_26e077_00396b4c(&frame.f_2c);
  gen_callee_b5e7f2_00396958(((void *) value) + 0x10, &frame.f_2c);
  gen_callee_e0c334_0038ad98(frame.f_20);
  gen_callee_01936d_0038be44(frame.f_2c, frame.f_28, frame.f_30);
  if (frame.f_2c != 0)
  {
    gen_callee_8940b3_00331254(frame.f_2c);
  }
  gen_callee_b4a87e_0015e75c(value);
  value->f_30 = 0;
  value->f_2c = 0;
  return;
}
