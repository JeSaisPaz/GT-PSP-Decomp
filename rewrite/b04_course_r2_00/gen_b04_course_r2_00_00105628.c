/* GT PSP EBOOT 0x00105628 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00105628(Arg0Object_290a48 *value)
{
  value->u32_4 = 1;
  value->u8_15 = 0;
  switch (value->s32_c)
  {
    case 1:
      value->u8_1 = 0;
      break;

    case 2:
      value->u8_1 = 1;
      break;

    case 3:

    case 6:
      value->u8_14 = 1;
      value->u32_4 = 2;
      break;

    case 4:
      value->u32_4 = 2;
      value->u8_14 = 0;
      break;

    case 5:
      value->u8_14 = 1;
      value->u8_15 = 1;
      value->u32_4 = 1;

  }

  if (((value->s32_c - 3U) < 2) && (value->s32_10 != 0))
  {
    value->u8_15 = 1;
    value->u32_4 = 1;
  }
  return;
}
