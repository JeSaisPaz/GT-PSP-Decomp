/* GT PSP EBOOT 0x00288628 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_00288628(GenObj_26_d_arg0_deebb1 *value, GenObj_26_d_arg1_f6e7e9 *object2)
{
  s32 state;
  GT_LOAD_FN(GenVfn_00288628_1, GT_LOAD_P(GenVt_00288628_object2, object2->f_0)->f_8)(object2, value->f_78);
  state = value->f_30;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_004adcc0);
  }
  return gen_callee_0028c7cc(state, object2);
}
