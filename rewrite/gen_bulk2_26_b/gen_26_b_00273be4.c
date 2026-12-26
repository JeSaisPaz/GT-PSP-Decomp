/* GT PSP EBOOT 0x00273be4 - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_00273be4(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_00273be4 frame;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee3_00257a78(frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_26_b_00273be4_obj1, frame.f_20[0]) == 0)
    {
      gen_callee_00257b7c(gen_str_004ace38);
    }
    GT_LOAD_FN(GenVfn_00273be4_1, GT_LOAD_P(GenVt_00273be4_obj1, GT_LOAD_P(GenObj_26_b_00273be4_obj1, frame.f_20[0])->f_0)->f_e8)(GT_LOAD_P(GenObj_26_b_00273be4_obj1, frame.f_20[0]), value4);
    gen_callee_002579ec(frame.f_20);
  }
  return;
}
