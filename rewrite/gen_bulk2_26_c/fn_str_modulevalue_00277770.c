/* GT PSP EBOOT 0x00277770 - leaf helper */
#include "gen_bulk2_26_c.h"

void *fn_str_modulevalue_00277770(void *value, GenObj_26_c_arg1_dd266b *value2)
{
  GenFrame_00277770 frame;
  void *handle;
  GenObj_26_c_00277770_ptr *entry;
  s32 state;
  u32 result;
  void *handle2;
  gen_callee_002a75dc(frame.f_28);
  gen_callee_002a7a8c(frame.f_28, gen_str_004ad2e0);
  handle = gen_callee_00259454(value2);
  result = gen_callee_002a7a8c(frame.f_28, handle);
  gen_callee2_002a7a8c(result, gen_arru8_004ad2f0);
  entry = GT_LOAD_P(GenObj_26_c_00277770_ptr, value2->f_14);
  if (entry == 0)
  {
    gen_callee_002a7a8c(frame.f_28, gen_str_004ad2f4);
  }
  else
  {
    GT_LOAD_FN(GenVfn_00277770_1, GT_LOAD_P(GenVt_00277770_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
    gen_callee_002a7710(frame.f_28, &frame.f_2c);
    if ((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0)
    {
      state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff);
      if (state < 1)
      {
        gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_2f);
      }
    }
  }
  gen_callee_002a7a8c(frame.f_28, gen_arru8_004ad2fc);
  handle2 = gen_callee_002a7540(frame.f_28);
  gen_callee_00384f44(value, handle2);
  if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), &frame.f_30);
  }
  return value;
}
