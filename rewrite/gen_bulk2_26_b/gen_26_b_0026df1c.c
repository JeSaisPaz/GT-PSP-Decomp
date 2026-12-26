/* GT PSP EBOOT 0x0026df1c - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_0026df1c(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_0026df1c frame;
  gen_callee2_0026de70(frame.f_20, object2);
  if (GT_LOAD_P(GenObj_26_b_0026df1c_obj1, frame.f_20[0]) == 0)
  {
    gen_callee_00257b7c(gen_str_004aca94);
  }
  GT_LOAD_FN(GenVfn_0026df1c_1, GT_LOAD_P(GenVt_0026df1c_obj1, GT_LOAD_P(GenObj_26_b_0026df1c_obj1, frame.f_20[0])->f_0)->f_120)(GT_LOAD_P(GenObj_26_b_0026df1c_obj1, frame.f_20[0]));
  return gen_callee_002579ec(frame.f_20);
}
