/* GT PSP EBOOT 0x002c64f4 - leaf helper */
#include "r5_up108.h"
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

u32 r5_up108_002c64f4(u32 source, void *input)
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
    callee_0032aeb8(gen_arrs32_004fc3e8);
    flags = 0;
  }
  return flags;
}
