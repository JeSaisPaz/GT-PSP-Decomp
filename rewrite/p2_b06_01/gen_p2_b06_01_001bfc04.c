/* GT PSP EBOOT 0x001bfc04 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bfc04(float value_float, float value2_float, void *value3, u32 value4, u32 value5)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  Frame_001bfc04 frame;
  u32 result;
  result = FUN_2dd3_00257c20(0x2c, 4);
  FUN_001bf684(gt_fpu_from_bits(value), gt_fpu_from_bits(value2), result, value4, value5);
  frame.slot_40[0] = result;
  thunk_FUN_00257ab8(value3, frame.slot_40);
  return;
}
