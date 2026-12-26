/* GT PSP EBOOT 0x002c7a58 - leaf helper */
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

u32 r5_up109_002c7a58(GenObj_up109_arg0_a82db8 *source_object)
{
  u32 flags;
  flags = 1;
  if ((GT_LOAD_P(GenObj_up109_GenObjNest_002c7a58_1, source_object->f_0)->f_a4 != '\0') || (GT_LOAD_P(GenObj_up109_GenObjNest_002c7a58_1, source_object->f_0)->f_a5 != '\0'))
  {
    flags = 0;
  }
  return flags;
}
