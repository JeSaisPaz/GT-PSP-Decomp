/* GT PSP EBOOT 0x00059010 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_00059010(GenObj_front_04_arg0_b5763a *object)
{
  u32 result;
  gen_callee_a875ed_003304e0(((void *) object) + 8);
  if (GT_LOAD_P(GenObj_front_04_GenObjNest_00059010_1, object->f_0)->f_17 == '\0')
  {
    result = gen_callee_525329_00058f00(object);
  }
  else
  {
    result = gen_callee_4b21ae_00057f5c(object);
  }
  gen_callee_bdf83c_0033057c(((void *) object) + 8);
  return result;
}
