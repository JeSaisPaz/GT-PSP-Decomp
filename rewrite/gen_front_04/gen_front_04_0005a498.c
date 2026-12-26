/* GT PSP EBOOT 0x0005a498 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005a498(GenObj_front_04_arg0_e293d3 *object, s32 value2)
{
  if (value2 == 0)
  {
    value2 = GT_LOAD_P(GenObj_front_04_GenObjNest_0005a498_1, object->f_0)->f_8c;
  }
  gen_callee_7d2ae3_0008dc54(((void *) GT_LOAD_P(GenObj_front_04_GenObjNest_0005a498_1, object->f_0)) + 0x3f80, value2);
  return;
}
