/* GT PSP EBOOT 0x001073e0 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_001073e0(float value_float, Arg1Object_3d0834 *value2, u32 value3, u8 value4)
{
  u32 value = gt_fpu_bits(value_float);
  s32 offset;
  LocalView_b04_course_r2_00_001073e0_tmp2 *object_ptr;
  offset = value2->s32_5c;
  object_ptr = (LocalView_b04_course_r2_00_001073e0_tmp2 *) (((u8 *) (((void *) value2) + (offset * 0xc))) + 0x40);
  if (offset < 2)
  {
    value2->s32_5c = offset + 1;
    object_ptr->u32_4 = value3;
    object_ptr->u8_c = value4;
    object_ptr->u32_8 = value;
  }
  return;
}
