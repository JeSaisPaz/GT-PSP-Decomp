/* GT PSP EBOOT 0x000a99b8 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000a99b8_op(float value_float, float value2_float, float value3_float, float value4_float, float value5_float, float fvalue6, GenObj_rem_arg6_6ab93d *value7)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  u32 value3 = gt_fpu_bits(value3_float);
  u32 value4 = gt_fpu_bits(value4_float);
  u32 value5 = gt_fpu_bits(value5_float);
  value7->f_41c = value;
  value7->f_420 = value2;
  value7->f_424 = value3;
  value7->f_428 = value4;
  value7->f_42c = value5;
  value7->f_430 = gen_data_004d9104 * fvalue6;
  gen_callee_000a976c(value7);
  return;
}
