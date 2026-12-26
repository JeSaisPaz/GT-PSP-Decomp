/* GT PSP EBOOT 0x000a0630 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_000a0630(GenObj_front_08_arg0_30683a *value)
{
  float fvalue;
  fvalue = GenBitsF32((u32) 0);
  if (GT_LOAD_P(GenObj_front_08_GenObjNest_000a0630_1, value->f_18) != 0)
  {
    fvalue = GenBitsF32((u32) GT_LOAD_P(GenObj_front_08_GenObjNest_000a0630_2, GT_LOAD_P(GenObj_front_08_GenObjNest_000a0630_1, value->f_18)->f_8)->f_520);
  }
  return fvalue;
}
