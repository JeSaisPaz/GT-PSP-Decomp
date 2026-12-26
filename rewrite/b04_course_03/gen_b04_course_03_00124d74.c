/* GT PSP EBOOT 0x00124d74 - leaf helper */
#include "b04_course_03.h"
void *gen_b04_course_03_00124d74(void *value, Arg1Object_42fa0c *value2)
{
  LocalView_b04_course_03_00124d74_tmp *object_ptr;
  float value_f;
  object_ptr = FUN_00123120(value2);
  value_f = (float) FUN_00124d44(value2);
  if (value2->u8_2107 == '\0')
  {
    FUN_fc8f_0034a360(value_f, GenBitsF32((u32) 0x3fe38e39), gt_fpu_from_bits(object_ptr->u32_84), gt_fpu_from_bits(object_ptr->u32_88), value);
  }
  else
  {
    FUN_fc8f_0034a360(GenMulF(GenMulF(value_f, 9.0f), 0.0625f), GenBitsF32((u32) 0x3fe38e39), gt_fpu_from_bits(object_ptr->u32_84), gt_fpu_from_bits(object_ptr->u32_88), value);
  }
  return value;
}
