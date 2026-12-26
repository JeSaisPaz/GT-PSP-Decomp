/* GT PSP EBOOT 0x0009c258 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009c258(GenObj_front_08_arg0_6b50aa *value)
{
  u32 state;
  u32 word;
  state = (GT_LOAD_P(GenObj_front_08_GenObjNest_0009c258_1, value->f_c)->f_ab8 & 0x1ffffff) >> 0x15;
  word = 0xffffffff;
  if (state < 0xf)
  {
    word = state;
  }
  return word;
}
