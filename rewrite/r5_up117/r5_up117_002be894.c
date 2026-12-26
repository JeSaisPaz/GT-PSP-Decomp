/* GT PSP EBOOT 0x002be894 - leaf helper */
#include "r5_up117.h"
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

u32 r5_up117_002be894(GenObj_up117_arg0_6f585d *source_object)
{
  u32 flags;
  flags = 1;
  if ((GT_LOAD_P(GenObj_up117_GenObjNest_002be894_1, source_object->f_0) == 0) || (GT_LOAD_P(GenObj_up117_GenObjNest_002be894_1, source_object->f_0)->f_4 == 0))
  {
    flags = 0;
  }
  return flags;
}
