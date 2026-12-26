/* GT PSP EBOOT 0x002a4f88 - leaf helper */
#include "r5_up55.h"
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

void r5_up55_002a4f88(GenObj_up55_arg0_9266ff *source, void *input)
{
  s32 status;
  status = source->f_4;
  if (status == 0)
  {
    callee_00257b7c(gen_str_004af0b0);
  }
  callee_0042d3ac(status, input);
  return;
}
