/* GT PSP EBOOT 0x000a064c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_000a064c(GenObj_front_08_arg0_3bedd2 *value)
{
  float fvalue;
  fvalue = GenBitsF32((u32) 0);
  if (GT_LOAD_P(GenObj_front_08_GenObjNest_000a064c_1, value->f_18) != 0)
  {
    fvalue = GenBitsF32((u32) GT_LOAD_P(GenObj_front_08_GenObjNest_000a064c_2, GT_LOAD_P(GenObj_front_08_GenObjNest_000a064c_1, value->f_18)->f_8)->f_6d8);
  }
  return fvalue;
}
