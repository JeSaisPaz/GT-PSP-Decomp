/* GT PSP EBOOT 0x0009f844 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009f844(GenObj_front_08_arg0_1a835e *value)
{
  u32 word;
  word = 1;
  if ((GT_LOAD_P(GenObj_front_08_GenObjNest_0009f844_1, value->f_18) == 0) || (GT_LOAD_P(GenObj_front_08_GenObjNest_0009f844_2, GT_LOAD_P(GenObj_front_08_GenObjNest_0009f844_1, value->f_18)->f_8)->f_2 == '\0'))
  {
    word = 0;
  }
  return word;
}
