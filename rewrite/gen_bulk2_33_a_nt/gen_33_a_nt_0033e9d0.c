/* GT PSP EBOOT 0x0033e9d0 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

u32 gen_33_a_nt_0033e9d0(GenObj_33_a_nt_arg0_c018de *object, u32 value2, u32 value3, u32 value4, u8 value5)
{
  GenFrame_0033e9d0 frame;
  s32 state;
  u32 result;
  state = GT_LOAD_FN(GenVfn_0033e9d0_1, GT_LOAD_P(GenVt_0033e9d0_object, object->f_0)->f_a4)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, value5);
  if ((state != 0) && ((state = GT_LOAD_FN(GenVfn_0033e9d0_2, GT_LOAD_P(GenVt_0033e9d0_object, object->f_0)->f_a0)(object), state == 0)))
  {
    gen_callee_0033b478(frame.f_70);
    state = gen_callee_0033c43c(object, frame.f_70);
    if (state != 0)
    {
      result = gen_callee3_0033c950(object, frame.f_70, value2, value3, value4, value5);
      return result;
    }
  }
  return 0;
}
