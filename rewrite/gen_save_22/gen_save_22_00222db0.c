/* GT PSP EBOOT 0x00222db0 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_save_22_00222db0(GenObj_save_22_arg0_d4fb9b *value, u32 value2)
{
  GenFrame_00222db0 frame;
  u32 result;
  u32 result2;
  u32 result3;
  value->f_30 = value2;
  value->f_2c = 0;
  value->f_2d = 0;
  value->f_34 = 0;
  frame.f_1c = 0x10000;
  GT_STORE_P(frame.f_18 , gen_code_002230a4);
  frame.f_20 = 0;
  GT_STORE_P(frame.f_14 , value);
  result = gen_callee_56b65f_0032a314(1, 0);
  result2 = gen_callee_2fae6c_0032a134(result);
  result3 = gen_callee_7fc1d4_0031792c(&frame.f_18, &frame.f_20, result2, 0);
  value->f_28 = result3;
  return gt_ptr_from_u32(result3);
}
