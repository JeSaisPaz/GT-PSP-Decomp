/* GT PSP EBOOT 0x002c48a0 - leaf helper */
#include "r5_up105.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up105_002c48a0(float fvalue, u32 value2)
{
  if (fvalue < (-0.25f))
  {
    fvalue = GenSubF(-0.5f, fvalue);
  }
  else
    if (0.25f < fvalue)
  {
    fvalue = GenSubF(0.5f, fvalue);
  }
  callee_002dc244(fvalue, value2);
  return;
}
