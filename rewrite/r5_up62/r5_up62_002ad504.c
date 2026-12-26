/* GT PSP EBOOT 0x002ad504 - leaf helper */
#include "r5_up62.h"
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

void r5_up62_002ad504(GenObj_up62_arg0_b39130 *source)
{
  s8 status;
  u64 outcome;
  status = source->f_14;
  outcome = callee_0036dce0((s32) status);
  if (status < 0)
  {
    callee_0036d328((s32) outcome, (s32) ((outcome) >> 0x20), 0, 0x40700000);
  }
  return;
}
