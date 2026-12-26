/* GT PSP EBOOT 0x0027146c - leaf helper */
#include "r5_up44.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up44_0027146c(s32 source, s32 *source_object, void *input)
{
  s32 status;
  status = *source_object;
  if (status == 0)
  {
    callee_00257b7c(gen_str_004acd54);
  }
  callee_002760d8(status, source + 0x14, input);
  return;
}
