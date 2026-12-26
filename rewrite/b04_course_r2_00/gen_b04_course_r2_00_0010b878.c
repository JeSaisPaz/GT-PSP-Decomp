/* GT PSP EBOOT 0x0010b878 - leaf helper */
#include "b04_course_r2_00.h"
u32 gen_b04_course_r2_00_0010b878(Arg0Object_f43dbe *value)
{
  LocalView_b04_course_r2_00_0010b878_tmp *object_ptr;
  s32 offset;
  value->u8_2 = 1;
  value->u8_29 = 0xff;
  offset = 0;
  value->u8_1 = 1;
  value->u8_28 = 0xff;
  value->u8_2a = 0;
  value->u32_2c = 0;
  value->u32_c = 0;
  value->f32_24 = GenBitsF32((u32) 0x3f800000);
  value->u32_8 = 0;
  value->u32_18 = 0;
  value->u32_1c = 0;
  value->f32_20 = GenBitsF32((u32) 0x3f800000);
  object_ptr = (void *) value;
  do
  {
    offset = offset + 1;
    object_ptr->u32_80 = 0xdeadbeef;
    object_ptr = ((void *) object_ptr) + 4;
  }
  while (offset != 2);
  value->u32_88 = 0;
  value->u32_a4 = 0;
  value->u32_8c = 0;
  value->u32_90 = 0;
  value->u32_94 = 0;
  value->u32_98 = 0;
  value->u32_9c = 0;
  value->u32_a0 = 0;
  return gt_u32_from_ptr(((void *) value) + 0x88);
}
