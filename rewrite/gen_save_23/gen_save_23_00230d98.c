/* GT PSP EBOOT 0x00230d98 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00230d98(float value_float, u32 value2, u32 value3)
{
  (void) value2;
  u32 value = gt_fpu_bits(value_float);
  gen_callee_8f5b56_00230d78(gt_fpu_from_bits(value), gt_fpu_from_bits(0), gt_fpu_from_bits(0x3f800000), value2, value3);
  return;
}
