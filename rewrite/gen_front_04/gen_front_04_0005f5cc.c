/* GT PSP EBOOT 0x0005f5cc - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005f5cc(GenObj_front_04_arg0_27e25b *object, u32 value2, u32 value3)
{
  gen_callee_022722_0005f348(GT_LOAD_P(GenObj_front_04_GenObjNest_0005f5cc_1, object->f_0), value2, value3);
  gen_callee_3a1bc7_000d4b20(GT_LOAD_P(GenObj_front_04_GenObjNest_0005f5cc_1, object->f_0)->f_5ac, ((void *) GT_LOAD_P(GenObj_front_04_GenObjNest_0005f5cc_1, object->f_0)) + 0x44bc);
  return;
}
