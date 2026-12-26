/* GT PSP EBOOT 0x0011a0f8 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011a0f8(Arg0Object_13119e *object)
{
  FUN_00122d60(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c1cc0);
  object->u32_200 = 0;
  object->u32_20c = 0;
  object->f32_218 = GenBitsF32((u32) 0x3f800000);
  object->u32_1fc = 0;
  object->u32_1f8 = 0;
  object->u32_208 = 0;
  object->u32_204 = 0;
  object->u32_214 = 0;
  object->u32_210 = 0;
  object->u32_21c = 0;
  object->u32_224 = 0;
  object->u32_220 = 0;
  object->u32_228 = 0;
  object->u32_230 = 0;
  object->u32_22c = 0;
  object->f32_234 = GenBitsF32((u32) 0x42380000);
  object->u32_240 = 0;
  object->u32_238 = 0;
  object->u32_23c = 0;
  return;
}
