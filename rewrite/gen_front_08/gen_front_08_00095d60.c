/* GT PSP EBOOT 0x00095d60 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00095d60(GenObj_front_08_arg0_b72fa2 *object)
{
  u32 word;
  word = 0;
  if (GT_LOAD_P(GenObj_front_08_GenObjNest_00095d60_2, GT_LOAD_P(GenObj_front_08_GenObjNest_00095d60_1, object->f_0)->f_58) != 0)
  {
    word = GT_LOAD_P(GenObj_front_08_GenObjNest_00095d60_2, GT_LOAD_P(GenObj_front_08_GenObjNest_00095d60_1, object->f_0)->f_58)->f_10;
  }
  return word;
}
