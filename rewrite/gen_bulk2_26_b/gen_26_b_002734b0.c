/* GT PSP EBOOT 0x002734b0 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_002734b0(GenObj_26_b_arg0_18b325 *object, u32 value2, u32 value3)
{
  GenFrame_002734b0 frame;
  u32 word;
  word = 0;
  gen_callee_00259438(&frame.f_2c);
  GT_LOAD_FN(GenVfn_002734b0_2, GT_LOAD_P(GenVt_002734b0_object, object->f_0)->f_18)(object, &frame.f_2c, value3);
  if (GT_LOAD_P(GenObj_26_b_002734b0_obj1, frame.f_2c) != 0)
  {
    GT_STORE_P(frame.f_30 , object);
    gen_callee4_00257ab8(frame.f_28, &frame.f_30);
    word = 1;
    if (GT_LOAD_P(GenObj_26_b_002734b0_obj1, frame.f_2c) == 0)
    {
      gen_callee_00257b7c(gen_str_004ace6c);
    }
    GT_LOAD_FN(GenVfn_002734b0_1, GT_LOAD_P(GenVt_002734b0_obj1, GT_LOAD_P(GenObj_26_b_002734b0_obj1, frame.f_2c)->f_0)->f_1c)(GT_LOAD_P(GenObj_26_b_002734b0_obj1, frame.f_2c), value2, frame.f_28);
    gen_callee_002579ec(frame.f_28);
  }
  gen_callee_002579ec(&frame.f_2c);
  return word;
}
