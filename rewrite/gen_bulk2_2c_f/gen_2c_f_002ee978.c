/* GT PSP EBOOT 0x002ee978 - leaf helper */
#include "gen_bulk2_2c_f.h"
#include "../include/gt_fpu.h"

void gen_2c_f_002ee978(float value_f, GenObj_2c_f_arg1_9eba0d *object2, u32 value3)
{
  u32 value = gt_fpu_bits(value_f);
  u32 result;
  result = gen_callee2_002ee96c(GT_LOAD_P(void, object2->f_0));
  gen_callee_002ed0c4(gt_fpu_from_bits(value), result, value3);
  return;
}
