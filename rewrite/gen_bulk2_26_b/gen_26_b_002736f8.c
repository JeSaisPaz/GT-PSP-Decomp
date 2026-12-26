/* GT PSP EBOOT 0x002736f8 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_002736f8(void *value, u32 value2, u32 value3)
{
  GenFrame_002736f8 frame;
  u32 word;
  word = 0;
  gen_callee_00259438(&frame.f_2c);
  gen_callee_00273148(value, &frame.f_2c, value3);
  if (GT_LOAD_P(GenObj_26_b_002736f8_obj1, frame.f_2c) != 0)
  {
    GT_STORE_P(frame.f_30 , value);
    gen_callee4_00257ab8(frame.f_28, &frame.f_30);
    word = 1;
    if (GT_LOAD_P(GenObj_26_b_002736f8_obj1, frame.f_2c) == 0)
    {
      gen_callee_00257b7c(gen_str_004ace6c);
    }
    GT_LOAD_FN(GenVfn_002736f8_1, GT_LOAD_P(GenVt_002736f8_obj1, GT_LOAD_P(GenObj_26_b_002736f8_obj1, frame.f_2c)->f_0)->f_1c)(GT_LOAD_P(GenObj_26_b_002736f8_obj1, frame.f_2c), value2, frame.f_28);
    gen_callee_002579ec(frame.f_28);
  }
  gen_callee_002579ec(&frame.f_2c);
  return word;
}
