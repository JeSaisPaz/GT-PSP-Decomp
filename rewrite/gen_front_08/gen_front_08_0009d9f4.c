/* GT PSP EBOOT 0x0009d9f4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009d9f4(GenObj_front_08_arg0_2b9496 *value)
{
  u32 word;
  word = 0;
  if (GT_LOAD_P(GenObj_front_08_GenObjNest_0009d9f4_1, value->f_3c) != 0)
  {
    word = GT_LOAD_P(GenObj_front_08_GenObjNest_0009d9f4_1, value->f_3c)->f_8;
  }
  return word;
}
