/* GT PSP EBOOT 0x0007dd28 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007dd28(GenObj_front_06_arg0_a3b8a9 *value, u32 value2)
{
  GT_LOAD_P(GenObj_front_06_GenObjNest_0007dd28_1, value->f_c)->f_16ec = (GT_LOAD_P(GenObj_front_06_GenObjNest_0007dd28_1, value->f_c)->f_16ec & 0xfffffffd) | ((value2 & 1) << 1);
  return;
}
