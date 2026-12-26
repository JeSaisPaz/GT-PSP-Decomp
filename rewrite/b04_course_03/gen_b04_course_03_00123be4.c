/* GT PSP EBOOT 0x00123be4 - leaf helper */
#include "b04_course_03.h"
u32 gen_b04_course_03_00123be4(u32 value, Arg1Object_93e6bf *object2, u32 value3_word, u32 value4_word)
{
  u8 value3 = (u8) value3_word;
  u8 value4 = (u8) value4_word;
  u8 word;
  s32 offset;
  s32 delta;
  s32 state;
  s32 distance;
  state = object2->s32_8;
  distance = state;
  if ((*((s32 *) (((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + (state * 8)))) == 0)
  {
    delta = object2->s32_4;
    offset = 0;
    while (word = offset < delta, offset = offset + 1, word)
    {
      delta = (u32) FUN_2dd3_00123bc8(value, *((u32 *) ((((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + (distance * 8)) + 4)));
      distance = object2->s32_8;
      if (delta != 0)
        break;
      if (value4 == '\0')
      {
        distance = distance + 1;
        object2->s32_8 = distance;
      }
      else
      {
        distance = distance + (-1);
        object2->s32_8 = distance;
      }
      if (value3 == '\x01')
      {
        object2->s32_8 = 0;
        distance = 0;
        delta = object2->s32_4;
      }
      else
      {
        delta = object2->s32_4;
      }
      if (distance < delta)
      {
        if (distance < 0)
        {
          distance = delta + (-1);
          object2->s32_8 = distance;
        }
      }
      else
      {
        distance = 0;
        object2->s32_8 = 0;
      }
    }

  }
  if (state != distance)
  {
    FUN_3d38_001234c8(value, object2);
  }
  return (u8) (state == distance);
}
