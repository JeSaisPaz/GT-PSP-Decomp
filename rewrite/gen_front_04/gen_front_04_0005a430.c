/* GT PSP EBOOT 0x0005a430 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005a430(GenObj_front_04_arg0_81921f *object)
{
  void *handle;
  void *handle2;
  handle = gen_callee_a2f526_00112474();
  gen_callee_88620f_00112194(handle);
  handle2 = gen_callee_fb19bd_000c3f64();
  gen_callee_f39b60_000c38b4(handle2);
  gen_callee_c135cd_000d3214(GT_LOAD_P(GenObj_front_04_GenObjNest_0005a430_1, object->f_0)->f_5ac, 1);
  gen_callee_0fa7de_000d6fbc(GT_LOAD_P(GenObj_front_04_GenObjNest_0005a430_1, object->f_0)->f_5ac, 0);
  gen_callee_610ca9_fixe2f574_000d0d24(GT_LOAD_P(GenObj_front_04_GenObjNest_0005a430_2, GT_LOAD_P(GenObj_front_04_GenObjNest_0005a430_1, object->f_0)->f_3f50)->f_7c);
  return;
}
