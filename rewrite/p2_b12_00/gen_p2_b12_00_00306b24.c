/* GT PSP EBOOT 0x00306b24 - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_00306b24(Arg0Object_cd63f9 *object)
{
  u32 word;
  u32 offset;
  u32 value;
  value = 0;
  FUN_003304e0(((void *) object) + 0x48);
  offset = object->u32_4;
  if (offset != object->u32_0)
  {
    do
    {
      word = value << 8;
      value = word | ((u8) ((u32 *) object)[offset + 2]);
      offset = (offset + 1) & 0xf;
      if (offset == object->u32_0)
        break;
    }
    while ((word & 0xff000000) == 0);
  }
  FUN_0033057c(((void *) object) + 0x48);
  return value;
}
