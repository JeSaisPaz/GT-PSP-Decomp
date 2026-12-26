/* GT PSP EBOOT 0x0005cad8 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005cad8(GenObj_front_04_arg0_6877cc *object, u32 value2, GenObj_front_04_arg2_9e0ef1 *value3)
{
  if ((value3 != 0) && (value3->f_3 != (-1)))
  {
    gen_callee_e2b109_0005cad0(object, value2, (s32) value3->f_3);
  }
  gen_callee_d46689_000d3560(GT_LOAD_P(GenObj_front_04_GenObjNest_0005cad8_1, object->f_0)->f_5ac, value2, value3);
  return;
}
