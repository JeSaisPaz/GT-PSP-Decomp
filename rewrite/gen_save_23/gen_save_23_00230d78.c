/* GT PSP EBOOT 0x00230d78 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00230d78(float value_float, float value2_float, float value3_float, u32 value4, u32 value5)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  u32 value3 = gt_fpu_bits(value3_float);
  (void) value4;
  gen_callee_1a83ff_002b84c4(gt_fpu_from_bits(value2), gt_fpu_from_bits(value3), gt_fpu_from_bits(value), value5, 0x7fffffff);
  return;
}
