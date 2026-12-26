/* GT PSP EBOOT 0x0009f65c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009f65c(GenObj_front_08_arg0_803af0 *value)
{
  u32 word;
  word = 1;
  if ((GT_LOAD_P(GenObj_front_08_GenObjNest_0009f65c_1, value->f_1e4) == 0) || (GT_LOAD_P(GenObj_front_08_GenObjNest_0009f65c_1, value->f_1e4)->f_439 == '\0'))
  {
    word = 0;
  }
  return word;
}
