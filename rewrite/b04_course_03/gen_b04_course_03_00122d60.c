/* GT PSP EBOOT 0x00122d60 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00122d60(Arg0Object_a31912 *object)
{
  u8 word;
  s32 offset;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c20b8);
  offset = 3;
  do
  {
    word = offset != 0;
    offset = offset + (-1);
  }
  while (word);
  FUN_00122c2c(object);
  return;
}
