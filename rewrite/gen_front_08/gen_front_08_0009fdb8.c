/* GT PSP EBOOT 0x0009fdb8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009fdb8(GenObj_front_08_arg0_774f06 *value)
{
  u32 word;
  word = 0;
  if (GT_LOAD_P(GenObj_front_08_GenObjNest_0009fdb8_1, value->f_18) != 0)
  {
    word = GT_LOAD_P(GenObj_front_08_GenObjNest_0009fdb8_1, value->f_18)->f_c;
  }
  return word;
}
