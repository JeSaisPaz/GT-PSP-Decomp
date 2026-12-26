/* GT PSP EBOOT 0x0010574c - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010574c(Arg0Object_cc142a *object)
{
  object->f32_8 = GenBitsF32((u32) 0x3d051eb8);
  object->u32_c = 3;
  object->f32_18 = GenBitsF32((u32) 0x3f800000);
  object->u8_14 = 1;
  object->u32_1c = 0x780;
  object->u32_20 = 0x438;
  object->f32_24 = GenBitsF32((u32) 0xbf000000);
  object->f32_28 = GenBitsF32((u32) 0x3e619b91);
  object->u8_2c = 0;
  object->u8_0 = 0;
  object->u8_1 = 0;
  object->u32_4 = 1;
  object->u32_10 = 0;
  object->u8_15 = 0;
  FUN_00105628(object);
  return;
}
