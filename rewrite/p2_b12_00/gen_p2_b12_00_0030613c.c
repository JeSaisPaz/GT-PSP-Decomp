/* GT PSP EBOOT 0x0030613c - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0030613c(Arg0Object_cd63f9 *object)
{
  u32 offset;
  u32 word;
  word = 0;
  FUN_003304e0(((void *) object) + 0x48);
  for (offset = object->u32_4; offset != object->u32_0; offset = (offset + 1) & 0xf)
  {
    word = (word << 8) | ((u32) ((u8) ((u32 *) object)[offset + 2]));
  }

  FUN_0033057c(((void *) object) + 0x48);
  return word;
}
