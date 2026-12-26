/* GT PSP EBOOT 0x003b9828 - leaf helper */
#include "gen_r7u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r7u_sample_003b9828(GenObj_r7u_sample_arg0_24b6f4 *value, void *value2, GenObj_r7u_sample_arg2_4f59a2 *object3)
{
  s32 state;
  u32 word;
  if ((GT_LOAD_P(GenObj_r7u_sample_GenObjNest_003b9828_1, value->f_4)->f_2c == 0) && ((state = gen_callee_00102398(((void *) value) + 0x34), state != 0)))
  {
    word = 0;
  }
  else
  {
    state = gen_callee_00331fd8(value2, gen_str_0049cdbc);
    if (state == 0)
    {
      GT_LOAD_FN(GenVfn_003b9828_1, GT_LOAD_P(GenVt_003b9828_object3, object3->f_0)->f_c)(object3, GT_LOAD_P(GenObj_r7u_sample_GenObjNest_003b9828_3, GT_LOAD_P(GenObj_r7u_sample_GenObjNest_003b9828_2, value->f_18)->f_48)->f_18, 0, gt_ptr_from_u32(*((u32 *) (((void *) object3) + 0x0))));
      word = 1;
    }
    else
    {
      word = 0;
    }
  }
  return word;
}
