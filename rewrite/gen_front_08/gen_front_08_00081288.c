/* GT PSP EBOOT 0x00081288 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00081288(GenObj_front_08_arg0_a1129c *value, u32 value2)
{
  GT_LOAD_P(GenObj_front_08_GenObjNest_00081288_1, value->f_c)->f_78 = (GT_LOAD_P(GenObj_front_08_GenObjNest_00081288_1, value->f_c)->f_78 & 0xffffbfff) | ((value2 & 1) << 0xe);
  return;
}
