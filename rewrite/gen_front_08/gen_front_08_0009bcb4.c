/* GT PSP EBOOT 0x0009bcb4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009bcb4(GenObj_front_08_arg0_1a0097 *value)
{
  u32 word;
  word = 0;
  if (((GT_LOAD_P(GenObj_front_08_GenObjNest_0009bcb4_1, value->f_8)->f_48 << 0x1e) < 0) || ((GT_LOAD_P(GenObj_front_08_GenObjNest_0009bcb4_1, value->f_c)->f_48 << 0x1e) < 0))
  {
    word = 1;
  }
  return word;
}
