/* GT PSP EBOOT 0x001bf684 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bf684(float value_float, float value2_float, Arg2Object_5733c2 *object3, u32 value4, void *object5)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  /* 0x161984 reads a0..a2: a1, a2 are forwarded untouched from entry */
  FUN_5f3d_00161984(gt_u32_from_ptr(object3), value4, object5);
  object3->u32_28 = value2;
  GT_STORE_P(object3->ptr_0 , gen_tbl_004c6250);
  object3->u32_24 = value;
  return;
}
