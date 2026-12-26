/* GT PSP EBOOT 0x0026dc1c - leaf helper */
#include "r5_up40.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up40_0026dc1c(u32 source)
{
  u32 outcome;
  u32 flags;
  u32 computed;
  u32 bits;
  bits = 0x7f;
  outcome = callee_00420c50(gt_ptr_from_u32(source));
  flags = outcome & 0x7f;
  if ((outcome & 0x80) != 0)
  {
    flags = outcome;
    do
    {
      computed = callee_00420c50(gt_ptr_from_u32(source));
      outcome = outcome << 1;
      flags = (flags << 8) | computed;
      bits = ((bits >> 1) << 8) | 0xff;
    }
    while ((outcome & 0x80) != 0);
    flags = bits & flags;
  }
  return flags;
}
