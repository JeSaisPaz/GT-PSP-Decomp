/* GT PSP EBOOT 0x00213b68 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00213b68(float value, float value2_float, Arg2Object_2afe0e *object3, u32 value4)
{
  u32 value2 = gt_fpu_bits(value2_float);
  float value_f;
  value_f = GenBitsF32((u32) value2);
  if (GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00213b68_1, object3->ptr_0)->s32_0 != 0)
  {
    value_f = value;
    value = GenBitsF32((u32) value2);
  }
  FUN_8253_00162cf0(value, value_f, value4);
  return;
}
