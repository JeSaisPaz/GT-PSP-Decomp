/* GT PSP EBOOT 0x001254f8 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_001254f8(Arg0Object_1db263 *value)
{
  u32 result;
  u32 word;
  result = FUN_e041_001239e0(value->u32_8);
  word = 0;
  switch (result)
  {
    case 0:
      word = 0;
      break;

    case 1:
      word = 1;
      break;

    case 2:
      word = 2;
      break;

    case 3:
      word = 3;
      break;

    case 4:
      word = 4;
      break;

    case 5:
      word = 5;

  }

  return word;
}
