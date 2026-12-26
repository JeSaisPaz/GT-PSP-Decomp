/* GT PSP EBOOT 0x002be864 - leaf helper */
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

u32 r5_up117_002be864(GenObj_up117_arg0_3d25fd *source_object)
{
  u32 flags;
  flags = 0xffffffff;
  if (((void *) GT_LOAD_P(GenObj_up117_GenObjNest_002be864_1, source_object->f_0)) != 0)
  {
    flags = (u32) GT_LOAD_P(GenObj_up117_GenObjNest_002be864_1, source_object->f_0)->f_0;
  }
  return flags;
}
