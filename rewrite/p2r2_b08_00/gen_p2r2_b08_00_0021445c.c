/* GT PSP EBOOT 0x0021445c - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0021445c(float value_float, float value2_float, float value3_float, float value4_float, void *value5, u32 value6)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  u32 value3 = gt_fpu_bits(value3_float);
  u32 value4 = gt_fpu_bits(value4_float);
  Frame_0021445c frame;
  frame.slot_20 = value;
  frame.slot_1c = value2;
  frame.slot_18 = value3;
  frame.slot_14 = value4;
  FUN_00214270(value5, value6, &frame.slot_20, &frame.slot_1c, &frame.slot_18, &frame.slot_14);
  return;
}
