/* GT PSP EBOOT 0x00248d7c - leaf helper */
#include "r4u_io.h"

s8 *r4u_io_00248d7c(s8 *object, s32 *object2)
{
  s32 word;
  word = 0;
  if (((u8) ((*object) - 0x30U)) < 10)
  {
    *object2 = 0;
    while (((((s32) (*object)) - 0x30U) & 0xff) < 10)
    {
      word = ((word * 10) + ((s32) (*object))) + (-0x30);
      object = object + 1;
      *object2 = word;
    }

  }
  return object;
}
