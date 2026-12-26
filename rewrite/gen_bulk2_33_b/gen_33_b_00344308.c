/* GT PSP EBOOT 0x00344308 - leaf helper */
#include "gen_bulk2_33_b.h"

u32 gen_33_b_00344308(GenObj_33_b_arg0_433778 *object, u16 value2)
{
  GenFrame_00344308 frame;
  s32 state;
  if (object->f_38 == 0)
  {
    gen_callee_0033ba98(frame.f_30);
    state = GT_LOAD_FN(GenVfn_00344308_1, GT_LOAD_P(GenVt_00344308_object, object->f_0)->f_54)(object, value2, frame.f_30, 1);
    if (((-1) < state) && ((state = GT_LOAD_FN(GenVfn_00344308_2, GT_LOAD_P(GenVt_00344308_object, object->f_0)->f_80)(object, state), state != 0)))
    {
      object->f_38 = state;
      return 1;
    }
  }
  return 0;
}
