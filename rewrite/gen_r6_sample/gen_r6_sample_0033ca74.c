/* GT PSP EBOOT 0x0033ca74 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r6_sample_0033ca74(GenObj_r6_sample_arg0_ae7adf *object, u32 value2, u32 value3, GenObj_r6_sample_arg3_1c7083 *object4, u32 value5, u8 value6)
{
  GenFrame_0033ca74 frame;
  s32 state;
  u32 result;
  state = GT_LOAD_FN(GenVfn_0033ca74_1, GT_LOAD_P(GenVt_0033ca74_object, object->f_0)->f_a4)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_u32_from_ptr(object4), value5, value6);
  if ((state != 0) && ((state = GT_LOAD_FN(GenVfn_0033ca74_2, GT_LOAD_P(GenVt_0033ca74_object, object->f_0)->f_a0)(object), state == 0)))
  {
    gen_callee_0033b478(frame.f_70);
    state = gen_callee_0033c43c(object, frame.f_70);
    if (state != 0)
    {
      object4->f_0 = 1;
      object4->f_4 = value2;
      result = gen_callee_0033c950(object, frame.f_70, value3, object4, value5, value6);
      return result;
    }
  }
  return 0;
}
