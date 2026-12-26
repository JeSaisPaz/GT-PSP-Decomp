/* GT PSP EBOOT 0x0023123c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023123c(float value_float, GenObj_save_23_arg1_6216ce *value2, u32 value3, u32 value4, u32 value5, u8 value6)
{
  u32 value = gt_fpu_bits(value_float);
  s32 state;
  s32 state2;
  state = value2->f_18;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8ec8);
  }
  gen_callee_2225cf_0023673c(state, value3, 0);
  state2 = value2->f_18;
  if (state2 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8ec8);
  }
  gen_callee_aaf543_002365bc(gt_fpu_from_bits(value), state2, value4, value5, value6);
  return;
}
