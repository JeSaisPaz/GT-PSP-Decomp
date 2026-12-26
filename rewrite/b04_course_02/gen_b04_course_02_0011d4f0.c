/* GT PSP EBOOT 0x0011d4f0 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011d4f0(Arg0Object_37669a *object, u32 value2, u32 value3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  (void) value2;
  FUN_00121fe4(object, value2);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c2000);
  object->u32_8 = value3;
  object->u32_c = 0;
  object->u32_18 = 0;
  object->u32_10 = 0;
  object->u32_14 = 0;
  object->u32_1c = 0;
  object->u32_28 = 0;
  object->u32_20 = 0;
  object->u32_24 = 0;
  object->u8_35 = value4;
  object->f32_2c = GenBitsF32((u32) 0x40a00000);
  object->f32_30 = GenBitsF32((u32) 0x42480000);
  object->u8_34 = 0;
  return;
}
