/* GT PSP EBOOT 0x0008fc78 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008fc78(GenObj_front_08_arg0_fc8c44 *object)
{
  if (GT_LOAD_P(GenObj_front_08_GenObjNest_0008fc78_1, object->f_0)->f_8 != 0)
  {
    gen_callee_8940b3_00331254(GT_LOAD_P(GenObj_front_08_GenObjNest_0008fc78_1, object->f_0)->f_8);
    *((u32 *) (((void *) GT_LOAD_P(GenObj_front_08_GenObjNest_0008fc78_1, object->f_0)) + 8)) = 0;
    GT_LOAD_P(GenObj_front_08_GenObjNest_0008fc78_1, object->f_0)->f_4 = 0;
  }
  return;
}
