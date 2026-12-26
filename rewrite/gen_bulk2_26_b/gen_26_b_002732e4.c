/* GT PSP EBOOT 0x002732e4 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_002732e4(void *value, u32 value2, u32 value3)
{
  GenFrame_002732e4 frame;
  u32 word;
  word = 0;
  gen_callee_00259438(&frame.f_2c);
  gen_callee_00273148(value, &frame.f_2c, value2);
  if (GT_LOAD_P(GenObj_26_b_002732e4_obj1, frame.f_2c) != 0)
  {
    GT_STORE_P(frame.f_30 , value);
    gen_callee4_00257ab8(frame.f_28, &frame.f_30);
    word = 1;
    if (GT_LOAD_P(GenObj_26_b_002732e4_obj1, frame.f_2c) == 0)
    {
      gen_callee_00257b7c(gen_str_004ace6c);
    }
    GT_LOAD_FN(GenVfn_002732e4_1, GT_LOAD_P(GenVt_002732e4_obj1, GT_LOAD_P(GenObj_26_b_002732e4_obj1, frame.f_2c)->f_0)->f_20)(GT_LOAD_P(GenObj_26_b_002732e4_obj1, frame.f_2c), frame.f_28, value3);
    gen_callee_002579ec(frame.f_28);
  }
  gen_callee_002579ec(&frame.f_2c);
  return word;
}
