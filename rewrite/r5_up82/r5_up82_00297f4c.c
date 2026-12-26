/* GT PSP EBOOT 0x00297f4c - leaf helper */
#include "r5_up82.h"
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

void r5_up82_00297f4c(u32 source, s32 *source_object)
{
  u32 outcome;
  s32 status;
  status = *source_object;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae570);
  }
  outcome = callee_00277cc0(status);
  callee_00297ed4(source, outcome, source_object);
  return;
}
