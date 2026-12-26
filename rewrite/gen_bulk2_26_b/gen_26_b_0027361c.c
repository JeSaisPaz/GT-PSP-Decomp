/* GT PSP EBOOT 0x0027361c - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_0027361c(GenObj_26_b_arg0_09bf39 *object, u32 value2, u32 value3)
{
  GenFrame_0027361c frame;
  u32 word;
  word = 0;
  gen_callee_00259438(&frame.f_2c);
  GT_LOAD_FN(GenVfn_0027361c_1, GT_LOAD_P(GenVt_0027361c_object, object->f_0)->f_18)(object, &frame.f_2c, value2);
  if (GT_LOAD_P(GenObj_26_b_0027361c_obj1, frame.f_2c) != 0)
  {
    GT_STORE_P(frame.f_30 , object);
    gen_callee4_00257ab8(frame.f_28, &frame.f_30);
    word = 1;
    if (GT_LOAD_P(GenObj_26_b_0027361c_obj1, frame.f_2c) == 0)
    {
      gen_callee_00257b7c(gen_str_004ace6c);
    }
    GT_LOAD_FN(GenVfn_0027361c_1, GT_LOAD_P(GenVt_0027361c_obj1, GT_LOAD_P(GenObj_26_b_0027361c_obj1, frame.f_2c)->f_0)->f_20)(GT_LOAD_P(GenObj_26_b_0027361c_obj1, frame.f_2c), frame.f_28, value3);
    gen_callee_002579ec(frame.f_28);
  }
  gen_callee_002579ec(&frame.f_2c);
  return word;
}
