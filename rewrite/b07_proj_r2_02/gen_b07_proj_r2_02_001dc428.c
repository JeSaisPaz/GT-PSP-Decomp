/* GT PSP EBOOT 0x001dc428 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001dc428(float value_float, float value2_float, Arg2Object_9b69ff *value3, s32 value4)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  Arg2Object_9b69ff *entry = (Arg2Object_9b69ff *) (((u8 *) (((void *) value3) + (value4 * 8))) + 0x1e0);
  entry->u32_c = value2;
  entry->u32_8 = value;
  FUN_001dc0e4(value3);
  return;
}
