/* GT PSP EBOOT 0x000ced2c - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *r2_rem_000ced2c_op(float value_f, float value2_f, void *value3, u32 *object4)
{
  u32 value = gt_fpu_bits(value_f);
  u32 value2 = gt_fpu_bits(value2_f);
  GenFrame_000ced2c frame;
  void *handle;
  handle = gen_callee_eee217_000d75c4(*object4);
  frame.f_30 = value2;
  frame.f_2c = value;
  gen_callee_bcd10f_000f75d8(value3, handle, &frame.f_30);
  return value3;
}
