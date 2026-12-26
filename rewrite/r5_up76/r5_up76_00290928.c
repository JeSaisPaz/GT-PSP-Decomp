/* GT PSP EBOOT 0x00290928 - leaf helper */
#include "r5_up76.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

s32 r5_up76_00290928(GenObj_up76_arg0_8b927a *source, u32 input)
{
  s32 flags;
  flags = 0;
  if (input < source->f_1c)
  {
    flags = source->f_14 + input;
  }
  return flags;
}
