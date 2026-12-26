/* GT PSP EBOOT 0x00085f64 - leaf helper */
#include "gen_sg2_b4.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b4_00085f64(GenObj_sg2_b4_arg0_c8e187 *object, GenObj_sg2_b4_arg1_98c85a *value2, GenObj_sg2_b4_arg2_29d747 *object3)
{
  GenFrame_00085f64 frame;
  u8 result;
  u32 result2;
  void *cursor;
  cursor = GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00085f64_1, object->f_0);
  result2 = GT_LOAD_FN(GenVfn_00085f64_1, GT_LOAD_P(GenVt_00085f64_object3, object3->f_0)->f_74)(object3, value2, object3);
  result = gen_callee_9a8ea0_003a63a8(cursor + 0x18, result2);
  value2->f_25 = result;
  frame.f_70 = GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00085f64_1, object->f_0)->f_0;
  frame.f_6c = 0;
  frame.f_74 = ((u32 *) GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00085f64_1, object->f_0))[1];
  frame.f_80 = gen_data_00485a64;
  frame.f_7c = gen_data_00485a68;
  frame.f_78 = 0;
  gen_callee_8ce4ef_003a6444(&frame.f_40, value2, object3, &frame.f_80);
  frame.f_68 = frame.f_40;
  frame.f_64 = frame.f_3c;
  frame.f_60 = frame.f_38;
  frame.f_5c = frame.f_34;
  gen_callee_5c27fe_003a6778(frame.f_30, &frame.f_70, &frame.f_78, &frame.f_68);
  return;
}
