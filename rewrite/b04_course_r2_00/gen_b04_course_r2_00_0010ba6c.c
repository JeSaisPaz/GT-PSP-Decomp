/* GT PSP EBOOT 0x0010ba6c - leaf helper */
#include "b04_course_r2_00.h"
u32 gen_b04_course_r2_00_0010ba6c(Arg0Object_bbf0e9 *object)
{
  object->u8_1 = 1;
  object->f32_4 = GenBitsF32((u32) 0x3f800000);
  object->u8_0 = 0;
  object->u8_2 = 0;
  FUN_002b4b80(((void *) object) + 8);
  FUN_002b4b80(((void *) object) + 0x18);
  object->u8_29 = 0xff;
  object->u8_28 = 0xff;
  object->u8_2a = 0;
  object->u32_2c = 0;
  return FUN_0010b878(object);
}
