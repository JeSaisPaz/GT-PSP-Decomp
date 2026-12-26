/* GT PSP EBOOT 0x002300dc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_002300dc(GenObj_save_23_arg0_12f1ce *object)
{
  GenFrame_002300dc frame;
  gen_callee_556738_0032a924();
  gen_callee_d4a319_00272aa0(frame.f_20);
  GT_LOAD_FN(GenVfn_002300dc_1, GT_LOAD_P(GenVt_002300dc_object, object->f_0)->f_cc)(object, frame.f_20, 0, 0);
  return gen_callee_3403e7_002579ec(frame.f_20);
}
