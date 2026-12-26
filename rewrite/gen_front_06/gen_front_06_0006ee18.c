/* GT PSP EBOOT 0x0006ee18 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006ee18(GenObj_front_06_arg0_ef4d99 *value, GenObj_front_06_arg1_9810c7 *object2)
{
  s32 state;
  void *handle;
  void *handle2;
  float fvalue;
  float fvalue2;
  s32 state2;
  GT_LOAD_P(GenObj_front_06_GenObjNest_0006ee18_1, value->f_5c)->f_100 = GT_LOAD_P(GenObj_front_06_GenObjNest_0006ee18_1, value->f_5c)->f_100 & 0xfffffffe;
  fvalue = (float) GT_LOAD_FN(GenVfn_0006ee18_1, GT_LOAD_P(GenVt_0006ee18_object2, object2->f_0)->f_1c)(object2, object2);
  fvalue2 = (float) gen_callee_c266cc_000670f8(value->f_8);
  gen_callee_866637_0006e8c0(GT_LOAD_P(GenObj_front_06_GenObjNest_0006ee18_1, value->f_5c), ((void *) value) + 0xc);
  gen_callee_3d2d84_0006e054(GenMulF(GenMulF(fvalue, fvalue2), 60.0f), GT_LOAD_P(GenObj_front_06_GenObjNest_0006ee18_1, value->f_5c));
  state = gen_callee_dcd76d_00067444(value->f_8, 3);
  if ((state == 0) && ((state2 = gen_callee_fdc3a9_000669a0(value->f_4, 5), state2 != 0)))
  {
    gen_callee_ff4e7a_0006b8cc(state2);
    gen_callee_bf7d62_0006b8e4(state2);
    handle2 = GT_LOAD_P(GenObj_front_06_GenObjNest_0006ee18_1, value->f_5c);
    handle = gen_callee_5e255f_0006b8d4(state2);
    gen_callee_71d46a_0006eac8(handle2, ((void *) value) + 0xc, handle);
    GT_LOAD_P(GenObj_front_06_GenObjNest_0006ee18_1, value->f_5c)->f_100 = GT_LOAD_P(GenObj_front_06_GenObjNest_0006ee18_1, value->f_5c)->f_100 | 1;
  }
  gen_callee_882d24_00106ebc(GenMulF(fvalue, fvalue2), ((void *) GT_LOAD_P(GenObj_front_06_GenObjNest_0006ee18_1, value->f_5c)) + 8);
  return;
}
