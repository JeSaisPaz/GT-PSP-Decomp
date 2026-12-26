/* GT PSP EBOOT 0x00234f98 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00234f98(float value_float, float value2_float, GenObj_save_23_arg2_ce6253 *value3)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  float fvalue;
  value3->f_14 = value;
  value3->f_18 = value2;
  gen_callee_bf8fb5_00234d28(0.0f, value3);
  fvalue = gen_callee_b1e57f_00234be0(value3);
  value3->f_2c = fvalue;
  return;
}
