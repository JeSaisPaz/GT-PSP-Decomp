/* GT PSP EBOOT 0x0012dadc - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_0012dadc(Arg0Object_2111a3 *value, s32 value2)
{
  u8 word;
  word = 0;
  if (value2 < 0x10)
  {
    word = *((((u8 *) GT_LOAD_P(void, value->voidptr_4)) + value2) + 0x78);
  }
  return (u8) (word);
}
