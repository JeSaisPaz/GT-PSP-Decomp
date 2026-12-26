/* GT PSP EBOOT 0x0009bc80 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009bc80(GenObj_front_08_arg0_4b9f4d *value)
{
  u32 word;
  word = 0;
  if (((GT_LOAD_P(GenObj_front_08_GenObjNest_0009bc80_1, value->f_8)->f_48 & 1) != 0) || ((GT_LOAD_P(GenObj_front_08_GenObjNest_0009bc80_1, value->f_c)->f_48 & 1) != 0))
  {
    word = 1;
  }
  return word;
}
