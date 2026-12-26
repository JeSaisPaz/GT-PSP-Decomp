/* GT PSP EBOOT 0x001070f4 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_001070f4(Arg0Object_9eba0d *object, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  u32 result;
  u32 *aux_ptr;
  u32 word;
  aux_ptr = GT_LOAD_P(void, object->voidptr_0);
  result = FUN_0010706c(value2);
  word = 1 << (result & 0x1f);
  if (value3 == '\0')
  {
    *aux_ptr = (*aux_ptr) & (~word);
  }
  else
  {
    *aux_ptr = (*aux_ptr) | word;
  }
  return;
}
