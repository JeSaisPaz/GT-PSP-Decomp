/* GT PSP EBOOT 0x000a06f4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float gen_front_08_000a06f4(GenObj_front_08_arg0_d35b81 *value)
{
  float fvalue;
  fvalue = GenBitsF32((u32) 0);
  if (GT_LOAD_P(GenObj_front_08_GenObjNest_000a06f4_1, value->f_18) != 0)
  {
    fvalue = GenBitsF32((u32) GT_LOAD_P(GenObj_front_08_GenObjNest_000a06f4_2, GT_LOAD_P(GenObj_front_08_GenObjNest_000a06f4_1, value->f_18)->f_c)->f_68);
  }
  return fvalue;
}
