/* GT PSP EBOOT 0x0011a220 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011a220(Arg0Object_41d8d7 *object)
{
  FUN_00122d60(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1d70);
  object->u32_1f8 = 0;
  object->u32_200 = 0;
  object->u32_1fc = 0;
  object->u32_204 = 0;
  object->u32_20c = 0;
  object->u32_208 = 0;
  object->f32_210 = GenBitsF32((u32) 0x42380000);
  object->u32_224 = 0xffffffff;
  object->u32_230 = 0;
  object->u32_214 = 0;
  object->u32_218 = 0;
  object->u32_21c = 0;
  object->u32_220 = 0;
  object->u32_228 = 0;
  object->u8_22c = 0;
  object->u32_234 = 0;
  object->u32_238 = 0;
  return;
}
