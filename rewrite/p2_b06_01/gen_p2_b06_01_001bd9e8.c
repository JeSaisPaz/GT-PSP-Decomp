/* GT PSP EBOOT 0x001bd9e8 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bd9e8(float value_float, Arg1Object_83a02f *value2, Arg2Object_b293d0 *object3)
{
  u32 value = gt_fpu_bits(value_float);
  u32 word;
  u32 data_word;
  u32 field_value;
  if (((void *) (&value2->u32_90)) != object3)
  {
    word = object3->u32_c;
    field_value = object3->u32_4;
    data_word = object3->u32_8;
    value2->u32_90 = object3->u32_0;
    value2->u32_9c = word;
    value2->u32_94 = field_value;
    value2->u32_98 = data_word;
  }
  value2->u32_a0 = value;
  return;
}
