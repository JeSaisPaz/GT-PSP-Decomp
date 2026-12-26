/* GT PSP EBOOT 0x0005b068 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005b068(float value_float, GenObj_front_04_arg1_fe4587 *object2, u8 value3)
{
  u32 value = gt_fpu_bits(value_float);
  GT_LOAD_P(GenObj_front_04_GenObjNest_0005b068_1, object2->f_0)->f_3fb9 = value3;
  GT_LOAD_P(GenObj_front_04_GenObjNest_0005b068_1, object2->f_0)->f_3fbc = value;
  return;
}
