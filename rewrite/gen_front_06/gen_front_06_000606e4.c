/* GT PSP EBOOT 0x000606e4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000606e4(GenObj_front_06_arg0_668616 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  gen_callee_090b72_0005fd8c(GT_LOAD_P(GenObj_front_06_GenObjNest_000606e4_1, object->f_0), value2, value3, value4, value5, value6);
  gen_callee_78b212_000d4f8c(GT_LOAD_P(GenObj_front_06_GenObjNest_000606e4_1, object->f_0)->f_5ac, ((void *) GT_LOAD_P(GenObj_front_06_GenObjNest_000606e4_1, object->f_0)) + 0x44a0);
  return;
}
