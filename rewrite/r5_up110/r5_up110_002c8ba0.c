/* GT PSP EBOOT 0x002c8ba0 - leaf helper */
#include "r5_up110.h"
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

void r5_up110_002c8ba0(GenObj_up110_arg0_a51c40 *source, s32 input)
{
  source->f_510 = input;
  if (input == 1)
  {
    source->f_518 = 2;
    source->f_514 = 0;
    return;
  }
  if (input < 2)
  {
    if (input == 0)
    {
      source->f_518 = 4;
      source->f_514 = 3;
      return;
    }
  }
  else
  {
    if (input == 2)
    {
      source->f_518 = 2;
      source->f_514 = 1;
      return;
    }
    if (input == 3)
    {
      source->f_518 = 2;
      source->f_514 = 2;
      return;
    }
  }
  source->f_514 = 0xffffffff;
  source->f_518 = 0;
  return;
}
