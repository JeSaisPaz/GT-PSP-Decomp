/* GT PSP EBOOT 0x00274490 - leaf helper */
#include "gen_bulk2_26_b.h"

void *gen_26_b_00274490(void *value, GenObj_26_b_arg1_350d6c *object2)
{
  GenFrame_00274490 frame;
  void *handle;
  u32 result;
  s32 state;
  u32 result2;
  u32 result3;
  u32 result4;
  void *handle2;
  u32 result5;
  gen_callee_002a75dc(frame.f_2c);
  handle = gen_callee3_002a7a8c(frame.f_2c, gen_arru8_004acec8);
  result = GT_LOAD_FN(GenVfn_00274490_1, GT_LOAD_P(GenVt_00274490_object2, object2->f_0)->f_24)(object2);
  result5 = gen_callee_00277db0(result);
  result2 = gen_callee4_002a7a8c(handle, result5);
  result3 = gen_callee2_002a7a8c(result2, gen_arru8_004acecc);
  result4 = gen_callee_002a7604(result3, object2);
  gen_callee2_002a7a8c(result4, gen_arru8_004aced0);
  handle2 = gen_callee_002a7540(frame.f_2c);
  gen_callee2_00384f44(value, handle2);
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }
  return value;
}
