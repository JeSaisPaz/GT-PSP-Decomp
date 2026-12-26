/* GT PSP EBOOT 0x002c6d3c - leaf helper */
#include "r5_up109.h"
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

u32 r5_up109_002c6d3c(u32 source, GenObj_up109_arg1_9266ff *input)
{
  s32 status;
  u32 flags;
  (void) source;
  if ((input == 0) || ((status = callee_002c64bc(input), status == 0)))
  {
    flags = 0x80001000;
  }
  else
  {
    status = callee_0033012c();
    flags = 0x80001005;
    if (status == input->f_4)
    {
      flags = 0;
    }
  }
  return flags;
}
