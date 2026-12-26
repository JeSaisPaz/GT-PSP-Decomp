/* GT PSP EBOOT 0x00343e9c - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00343e9c(GenObj_33_b_arg0_a58fd8 *object, u32 value2, float fvalue3, float fvalue4, float fvalue5, float fvalue6)
{
  s32 state;
  s32 state2;
  state = GT_LOAD_FN(GenVfn_00343e9c_1, GT_LOAD_P(GenVt_00343e9c_object, object->f_0)->f_84)(object, 0, value2, 0, fvalue3, fvalue4, fvalue5, fvalue6);
  if ((state < 0) || ((state2 = GT_LOAD_FN(GenVfn_00343e9c_2, GT_LOAD_P(GenVt_00343e9c_object, object->f_0)->f_80)(object, state), state2 == 0)))
  {
    return;
  }
  GT_LOAD_FN(GenVfn_00343e9c_3, GT_LOAD_P(GenVt_00343e9c_object, object->f_0)->f_94)(object, state2);
  GT_LOAD_FN(GenVfn_00343e9c_3, GT_LOAD_P(GenVt_00343e9c_object, object->f_0)->f_a8)(object, state2);
  return;
}
