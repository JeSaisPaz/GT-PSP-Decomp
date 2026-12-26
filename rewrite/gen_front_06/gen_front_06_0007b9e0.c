/* GT PSP EBOOT 0x0007b9e0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007b9e0(float value_float, GenObj_front_06_arg1_8c1689 *value2)
{
  u32 value = gt_fpu_bits(value_float);
  gen_callee_b24a8d_000785a4(((void *) value2) + 0x64);
  gen_callee_2c2d4d_0006b82c(value_float, value2->f_74 + 0x14);
  gen_callee_6cff7e_00081b50(gt_fpu_from_bits(value), value2->f_74 + 4);
  gen_callee_539202_0006b86c(value_float, value2->f_74 + 0x50);
  gen_callee_b24a8d_000785a4(((void *) value2) + 0x64);
  return;
}
