/* GT PSP EBOOT 0x001277e8 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_001277e8(Arg0Object_d3bea2 *object, u32 value2, Arg2Object_e868ff *value3)
{
  s32 state;
  u32 result;
  u32 word;
  s32 status;
  u32 value;
  s32 mode;
  word = value3->u32_24;
  value = word & (~object->u32_0);
  state = -(((s32) (value << 0x1b)) >> 0x1f);
  object->u8_15 = (s8) ((value & 0x3f) >> 5);
  object->u8_16 = (s8) ((value & 0x7f) >> 6);
  object->u32_0 = word;
  object->s8_14 = (s8) state;
  if (state != 0)
  {
    FUN_00127778(object, 0xffffffff);
  }
  if (object->u8_15 != '\0')
  {
    FUN_00127778(object, 1);
  }
  if (object->u8_16 != '\0')
  {
    FUN_001277d0(object);
  }
  status = (value3->s32_34 - (((s32) (value << 0x18)) >> 0x1f)) + (((s32) (value << 0x17)) >> 0x1f);
  object->u8_17 = status != 0;
  mode = FUN_00127768(object);
  if ((mode != 0) && (status != 0))
  {
    result = FUN_001277e0(object);
    FUN_00127558(value2, result, status);
    return;
  }
  return;
}
