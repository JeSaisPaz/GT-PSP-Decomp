/* GT PSP EBOOT 0x002848f0 - leaf helper */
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

u32 r5_up32_002848f0(GenObj_up32_arg0_8ca78a *value, u8 *object2)
{
  GenFrame_002848f0 frame;
  float old;
  old = value->f_14;
  value->f_14 = GenAddF(old, 1.0f);
  gen_callee_89db53_00283eec(frame.f_20, old);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_421647_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
