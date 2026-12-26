/* GT PSP EBOOT 0x0009da0c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009da0c(float value_float, GenObj_front_08_arg1_055bcb *value2, u32 value3)
{
  u32 value = gt_fpu_bits(value_float);
  u32 result;
  result = gen_callee_64e957_00148ff8(value2->f_54, value3);
  gen_callee_a0b209_00151490(gt_fpu_from_bits(value), result);
  return;
}
