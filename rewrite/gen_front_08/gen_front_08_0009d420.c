/* GT PSP EBOOT 0x0009d420 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009d420(GenObj_front_08_arg0_6252b2 *value)
{
  u8 word;
  word = 0;
  if (GT_LOAD_P(GenObj_front_08_GenObjNest_0009d420_1, value->f_50) != 0)
  {
    word = GT_LOAD_P(GenObj_front_08_GenObjNest_0009d420_1, value->f_50)->f_20;
  }
  return (u8) (word);
}
