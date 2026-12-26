/* GT PSP EBOOT 0x002b23ac - leaf helper */
#include "r5_up90.h"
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

u32 r5_up90_002b23ac(u32 *source_object)
{
  GenFrame_002b23ac frame;
  callee_0026de18(frame.f_20, gen_arrs32_004f2ed8);
  callee_002b234c(frame.f_1c, frame.f_20);
  if (source_object != frame.f_1c)
  {
    callee_421647_00257ad8(source_object, frame.f_1c[0]);
  }
  callee_3403e7_002579ec(frame.f_1c);
  return callee_3403e7_002579ec(frame.f_20);
}
