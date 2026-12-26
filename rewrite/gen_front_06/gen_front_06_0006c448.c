/* GT PSP EBOOT 0x0006c448 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006c448(float value_float, float value2_float, float value3_float, GenObj_front_06_arg3_388a86 *value4)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  u32 value3 = gt_fpu_bits(value3_float);
  GT_LOAD_P(GenObj_front_06_GenObjNest_0006c448_1, value4->f_c)->f_30 = value;
  GT_LOAD_P(GenObj_front_06_GenObjNest_0006c448_1, value4->f_c)->f_34 = value2;
  GT_LOAD_P(GenObj_front_06_GenObjNest_0006c448_1, value4->f_c)->f_38 = value3;
  return;
}
