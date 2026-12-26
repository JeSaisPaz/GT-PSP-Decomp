/* GT PSP EBOOT 0x001223ec - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_001223ec(Arg0Object_892640 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c2130);
  FUN_5ca4_00122384(object, 0.0f);
  object->f32_1c = GenBitsF32((u32) 0x3f800000);
  object->u32_20 = 0;
  object->f32_14 = GenBitsF32((u32) 0x3f800000);
  object->u32_18 = 0;
  object->u32_24 = 0;
  object->u32_28 = 0;
  return;
}
