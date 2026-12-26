/* GT PSP EBOOT 0x001257d8 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_001257d8(Arg0Object_1db263 *value, Arg1Object_c76783 *object2)
{
  LocalView_b04_course_03_001257d8_tmp *object_ptr;
  object_ptr = FUN_7699_001237b4(value->u32_8);
  object2->f32_0 = GenBitsF32((u32) object_ptr->u32_70);
  object2->f32_4 = GenBitsF32((u32) object_ptr->u32_74);
  object2->f32_8 = GenBitsF32((u32) object_ptr->u32_78);
  return;
}
