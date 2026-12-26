/* GT PSP EBOOT 0x002cc280 - leaf helper */
#include "r5_up112.h"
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

u32 r5_up112_002cc280(GenObj_up112_arg0_703aab *source)
{
  callee_00330888(((void *) source) + 4);
  if (source->f_60 == 0)
  {
    source->f_60_u32 = 1;
  }
  return callee_00330b24(((void *) source) + 4);
}
