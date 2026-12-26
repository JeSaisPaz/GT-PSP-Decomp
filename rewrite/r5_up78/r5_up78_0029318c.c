/* GT PSP EBOOT 0x0029318c - leaf helper */
#include "r5_up78.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up78_0029318c(GenObj_up78_arg0_e9f2b8 *source, u32 input, u32 target, u32 payload, u32 owner)
{
  if (GT_LOAD_FN(GenVfn_0029318c_1, source->f_14) == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0029318c_1, source->f_14)(input, target, payload, owner, owner);
  return;
}
