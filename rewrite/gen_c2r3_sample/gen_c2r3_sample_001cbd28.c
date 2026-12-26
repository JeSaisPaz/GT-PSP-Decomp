/* GT PSP EBOOT 0x001cbd28 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_c2r3_sample_001cbd28(GenObj_c2r3_sample_arg0_df1f3d *value, u32 value2, u32 value3)
{
  GenFrame_001cbd28 frame;
  u32 result;
  frame.f_20 = value3;
  gen_callee_00165188(frame.f_1c, &frame.f_20);
  gen_callee_001c9df8(value, value2, frame.f_1c);
  gen_callee_002579ec(frame.f_1c);
  result = gen_callee_001cbccc(value, value->f_198);
  value->f_1c0 = 2;
  value->f_1a0 = result;
  return;
}
