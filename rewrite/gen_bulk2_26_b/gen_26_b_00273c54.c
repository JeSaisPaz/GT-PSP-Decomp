/* GT PSP EBOOT 0x00273c54 - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_00273c54(void *value, u32 value2, u32 value3, u32 value4, u32 value5)
{
  GenFrame_00273c54 frame;
  gen_callee_00272aa0(frame.f_30);
  gen_callee_002734b0(value, frame.f_30, value3);
  if (GT_LOAD_P(GenObj_26_b_00273c54_obj1, frame.f_30[0]) != 0)
  {
    GT_LOAD_FN(GenVfn_00273c54_1, GT_LOAD_P(GenVt_00273c54_obj1, GT_LOAD_P(GenObj_26_b_00273c54_obj1, frame.f_30[0])->f_0)->f_cc)(GT_LOAD_P(GenObj_26_b_00273c54_obj1, frame.f_30[0]), value2, value4, value5);
  }
  gen_callee_002579ec(frame.f_30);
  return;
}
