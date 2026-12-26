/* GT PSP EBOOT 0x000670f8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_06_000670f8(GenObj_front_06_arg0_9a30aa *value)
{
  float fvalue;
  fvalue = GenBitsF32((u32) 0);
  if (GT_LOAD_P(GenObj_front_06_GenObjNest_000670f8_1, value->f_4)->f_14c == '\0')
  {
    fvalue = GT_LOAD_P(GenObj_front_06_GenObjNest_000670f8_1, value->f_4)->f_148;
  }
  return fvalue;
}
