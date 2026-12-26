/* GT PSP EBOOT 0x0007da5c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007da5c(float value_float, GenObj_front_06_arg1_19679c *value2)
{
  u32 value = gt_fpu_bits(value_float);
  GT_LOAD_P(GenObj_front_06_GenObjNest_0007da5c_1, value2->f_c)->f_16e8 = value;
  return;
}
