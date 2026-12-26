/* GT PSP EBOOT 0x00289b4c - leaf helper */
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

void r5_up37_00289b4c(u32 source, void *object2)
{
  GenFrame_00289b4c frame;
  callee_00271bdc(frame.f_20, object2);
  callee_00289ab4(source, frame.f_20, 1);
  callee_00271a88(frame.f_20);
  return;
}
