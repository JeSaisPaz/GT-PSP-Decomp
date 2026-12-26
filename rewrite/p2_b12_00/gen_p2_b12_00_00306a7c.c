/* GT PSP EBOOT 0x00306a7c - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_00306a7c(Arg0Object_cd63f9 *object, s32 value2)
{
  u32 offset;
  u32 word;
  FUN_003304e0(((void *) object) + 0x48);
  word = 0;
  offset = object->u32_4;
  for (; (offset != object->u32_0) && ((-1) < value2); value2 = value2 + (-1))
  {
    if (value2 == 0)
    {
      word = ((u32 *) object)[offset + 2];
    }
    offset = (offset + 1) & 0xf;
  }

  FUN_0033057c(((void *) object) + 0x48);
  return word;
}
