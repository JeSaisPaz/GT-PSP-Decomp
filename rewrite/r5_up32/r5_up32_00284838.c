/* GT PSP EBOOT 0x00284838 - leaf helper */
#include "r5_up32.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up32_00284838(GenObj_up32_arg0_8ca78a *value, u8 *object2)
{
  GenFrame_00284838 frame;
  float fvalue;
  fvalue = GenAddF(value->f_14, 1.0f);
  value->f_14 = fvalue;
  gen_callee_b1b8e1_00283eec(frame.f_20, fvalue);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
