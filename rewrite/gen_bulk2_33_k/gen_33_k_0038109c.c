/* GT PSP EBOOT 0x0038109c - leaf helper */
#include "gen_bulk2_33_k.h"

u32 gen_33_k_0038109c(GenObj_33_k_arg0_fa3ab2 *object, u32 value2, u32 value3)
{
  s32 state;
  s32 state2;
  s32 state3;
  state = GT_LOAD_FN(GenVfn_0038109c_1, GT_LOAD_P(GenVt_0038109c_object, object->f_0)->f_78)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  if (((state == 0) && ((state2 = GT_LOAD_FN(GenVfn_0038109c_2, GT_LOAD_P(GenVt_0038109c_object, object->f_0)->f_90)(object), state2 == 0))) && ((state3 = GT_LOAD_FN(GenVfn_0038109c_2, GT_LOAD_P(GenVt_0038109c_object, object->f_0)->f_ac)(object), state3 == 0)))
  {
    return 0;
  }
  return 1;
}
