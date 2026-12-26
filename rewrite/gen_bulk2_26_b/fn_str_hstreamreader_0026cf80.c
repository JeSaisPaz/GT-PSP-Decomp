/* GT PSP EBOOT 0x0026cf80 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 fn_str_hstreamreader_0026cf80(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_0026cf80 frame;
  gen_callee_0026cf28(frame.f_20, object2);
  if (GT_LOAD_P(GenObj_26_b_0026cf80_obj1, frame.f_20[0]) == 0)
  {
    gen_callee_00257b7c(gen_str_004aca14);
  }
  GT_LOAD_FN(GenVfn_0026cf80_1, GT_LOAD_P(GenVt_0026cf80_obj1, GT_LOAD_P(GenObj_26_b_0026cf80_obj1, frame.f_20[0])->f_0)->f_10c)(GT_LOAD_P(GenObj_26_b_0026cf80_obj1, frame.f_20[0]));
  return gen_callee_002579ec(frame.f_20);
}
