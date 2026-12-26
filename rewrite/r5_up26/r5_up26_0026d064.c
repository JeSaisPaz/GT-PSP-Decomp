/* GT PSP EBOOT 0x0026d064 - leaf helper */
#include "r5_up26.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up26_0026d064(GenObj_up26_arg0_7b257e *source)
{
  u32 flags;
  flags = 4;
  if (GT_LOAD_P(GenObj_up26_GenObjNest_0026d064_1, source->f_14) != 0)
  {
    flags = GT_LOAD_P(GenObj_up26_GenObjNest_0026d064_1, source->f_14)->f_14;
  }
  return flags;
}
