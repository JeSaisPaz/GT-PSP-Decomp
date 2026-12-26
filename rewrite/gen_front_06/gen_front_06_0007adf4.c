/* GT PSP EBOOT 0x0007adf4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007adf4(float value_float, GenObj_front_06_arg1_d22ddf *value2)
{
  u32 value = gt_fpu_bits(value_float);
  gen_callee_b24a8d_000785a4(((void *) value2) + 0x64);
  gen_callee_147ad1_0007e4b8(gt_fpu_from_bits(value), value2->f_74_u32);
  gen_callee_539202_0006b86c(value_float, value2->f_74 + 0x14);
  return;
}
