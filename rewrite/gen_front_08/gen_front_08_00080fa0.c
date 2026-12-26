/* GT PSP EBOOT 0x00080fa0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00080fa0(GenObj_front_08_arg0_90f99d *value, s32 value2, void *object3)
{
  if (GT_LOAD_P(GenObj_front_08_GenObjNest_00080fa0_1, value->f_40) != 0)
  {
    gen_callee_f227ba_002f7db0(GT_LOAD_P(GenObj_front_08_GenObjNest_00080fa0_1, value->f_40)->f_4c, value2 != 0, object3);
    value->f_70 = value2;
  }
  return;
}
