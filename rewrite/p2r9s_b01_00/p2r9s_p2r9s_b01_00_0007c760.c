/* GT PSP EBOOT 0x0007c760 - leaf helper */
#include "p2r9s_b01_00.h"
u32 p2r9s_p2r9s_b01_00_0007c760(Arg0Object_d1dad5 *object, u32 value2, u32 value3)
{
  u32 word;
  u64 result;
  if (object->s32_0 == 0)
  {
    result = FUN_0012d014(value3);
    object->u64_28 = result;
    if ((object->s32_28 == (-1)) && (object->s32_2c == (-1)))
    {
      word = 0;
    }
    else
    {
      object->s32_0 = 6;
      FUN_00067c14(value2);
      word = 1;
      object->s32_38 = object->s32_38 | 2;
    }
  }
  else
  {
    word = 0;
  }
  return word;
}
