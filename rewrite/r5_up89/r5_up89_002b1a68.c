/* GT PSP EBOOT 0x002b1a68 - leaf helper */
#include "r5_up89.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

u32 r5_up89_002b1a68(u32 *object)
{
  GenFrame_002b1a68 frame;
  gen_callee_fe1243_0026de18(frame.f_20, gen_arrs32_004f2ed8);
  gen_callee_cc09b6_002b1a08(frame.f_1c, frame.f_20);
  if (object != frame.f_1c)
  {
    gen_callee_421647_00257ad8(object, frame.f_1c[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_1c);
  return gen_callee_3403e7_002579ec(frame.f_20);
}
