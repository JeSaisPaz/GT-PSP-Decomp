/* GT PSP EBOOT 0x002bd5f8 - leaf helper */
#include "r5_up115.h"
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

u32 r5_up115_002bd5f8(GenObj_up115_arg0_5cb419 *source)
{
  u16 flags;
  flags = 0;
  if (GT_LOAD_P(GenObj_up115_GenObjNest_002bd5f8_1, source->f_30) != 0)
  {
    flags = GT_LOAD_P(GenObj_up115_GenObjNest_002bd5f8_1, source->f_30)->f_10;
  }
  return (u16) (flags);
}
