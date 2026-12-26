/* GT PSP EBOOT 0x0007dd40 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007dd40(GenObj_front_06_arg0_ee6f3e *value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  if (value2 < 4)
  {
    *((u8 *) (((void *) (((void *) GT_LOAD_P(GenObj_front_06_GenObjNest_0007dd40_1, value->f_c)) + (value2 * 0xb8))) + 0xdc4)) = value3;
    GT_LOAD_P(GenObj_front_06_GenObjNest_0007dd40_1, value->f_c)->f_16e0 = GT_LOAD_P(GenObj_front_06_GenObjNest_0007dd40_1, value->f_c)->f_16e0 | 0x20;
  }
  return;
}
