/* GT PSP EBOOT 0x0028382c - leaf helper */
#include "r5_up31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up31_0028382c(GenObj_up31_arg0_8ca78a *value)
{
  u32 word;
  word = 0;
  if ((value->f_14 <= (-1.1920929e-07f)) || (1.1920929e-07f <= value->f_14))
  {
    word = 1;
  }
  return word;
}
