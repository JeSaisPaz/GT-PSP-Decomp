/* GT PSP EBOOT 0x00131c68 - leaf helper */
#include "b04_course_04.h"
u32 gen_b04_course_04_00131c68(Arg0Object_041581 *value, u32 value2)
{
  (void) value2;
  Frame_00131c68 frame;
  u32 result;
  u8 word;
  word = 0;
  if ((value->s32_a8 != (-1)) || (value->s32_ac != (-1)))
  {
    result = FUN_001323fc();
    FUN_53eb_00132584(result, ((u64) (u32) (value->u32_ac) << 32) | (u32) (value->u32_a8), frame.slot_30);
    word = frame.slot_27 != '\0';
  }
  return (u8) (word);
}
