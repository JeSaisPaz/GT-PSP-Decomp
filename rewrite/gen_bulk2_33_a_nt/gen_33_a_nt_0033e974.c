/* GT PSP EBOOT 0x0033e974 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

u32 gen_33_a_nt_0033e974(GenObj_33_a_nt_arg0_620301 *object, u32 value2, u32 value3, u32 value4)
{
  (void) value3;
  GenFrame_0033e974 frame;
  s32 state;
  u32 word;
  state = GT_LOAD_FN(GenVfn_0033e974_1, GT_LOAD_P(GenVt_0033e974_object, object->f_0)->f_a4)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4);
  word = 0xffffffff;
  if (state != 0)
  {
    gen_callee_0033b478(frame.f_60);
    state = gen_callee_0033c43c(object, frame.f_60);
    word = 0xffffffff;
    if (state != 0)
    {
      word = (u32) frame.f_60[0];
    }
  }
  return word;
}
