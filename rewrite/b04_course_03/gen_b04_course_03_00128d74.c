/* GT PSP EBOOT 0x00128d74 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00128d74(Arg0Object_c65ba6 *value, Arg1Object_e11a1b *value2, Arg2Object_23c7bc *value3)
{
  u16 *aux_ptr;
  u8 word;
  LocalView_b04_course_03_00128d74_tmp *object_ptr;
  void *temp_ptr;
  s32 offset;
  value2->u16_152 = value3->u16_1e;
  offset = 0;
  value2->u8_154 = value3->u8_29;
  object_ptr = (void *) value2;
  temp_ptr = value;
  do
  {
    aux_ptr = (void *) (((u8 *) temp_ptr) + 0x108);
    offset = offset + 1;
    temp_ptr = ((u8 *) temp_ptr) + 2;
    object_ptr->u16_138 = *aux_ptr;
    object_ptr = ((void *) object_ptr) + 2;
  }
  while (offset != 0xc);
  value2->u16_150 = value->u16_120;
  value2->u8_157 = value->u8_122;
  word = value3->u8_24;
  value2->u8_156 = 0;
  value2->u8_155 = word;
  value2->u8_158 = value3->u8_23;
  return;
}
