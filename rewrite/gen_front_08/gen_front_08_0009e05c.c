/* GT PSP EBOOT 0x0009e05c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009e05c(GenObj_front_08_arg0_f0bde9 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  if (GT_LOAD_P(GenObj_front_08_GenObjNest_0009e05c_1, value->f_50) != 0)
  {
    GT_LOAD_P(GenObj_front_08_GenObjNest_0009e05c_1, value->f_50)->f_20 = value2;
  }
  return;
}
