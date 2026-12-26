/* GT PSP EBOOT 0x00284d50 - leaf helper */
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

void r5_up32_00284d50(GenObj_up32_arg0_e499c3 *value)
{
  GenFrame_00284d50 frame;
  if ((value->f_18 & 2) != 0)
  {
    frame.f_1c = value->f_140;
    if (frame.f_1c != 0)
    {
      frame.f_20 = value->f_138;
      gen_callee_a4f91f_00308508(((void *) value) + 0x20, &frame.f_20);
    }
    value->f_13c = 0;
    value->f_140_u32 = 0;
  }
  return;
}
