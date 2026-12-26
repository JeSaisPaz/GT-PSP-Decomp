/* GT PSP EBOOT 0x002bf91c - leaf helper */
#include "r5_up118.h"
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

u32 r5_r5_2b_2c_tail_002bf91c(GenObj_r5_2b_2c_tail_arg0_7b9932 *source)
{
  s32 status;
  u32 flags;
  s32 outcome;
  status = callee_002bf8ac(((void *) source) + 0x9dc);
  if (status < 1)
  {
    source->f_c98_u32 = 0xffffffff;
    flags = 0;
  }
  else
  {
    outcome = 0;
    if (source->f_ca8 == '\0')
    {
      if ((-1) < source->f_c98)
      {
        outcome = GenSrem(source->f_c98 + 1, status);
      }
    }
    else
    {
      if (status != source->f_c9c)
      {
        source->f_c9c = status;
        source->f_ca0 = 0;
        source->f_ca4 = 0;
      }
      outcome = callee_002bf0b4(source);
    }
    flags = 1;
    source->f_c98 = outcome;
  }
  return flags;
}
