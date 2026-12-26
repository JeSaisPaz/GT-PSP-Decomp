/* GT PSP EBOOT 0x00375bac - memmove */
#include "p2r9g_b13_01.h"
u32 *p2r9g_p2r9g_b13_01_00375bac(u32 *object, Arg1Object_158835 *object2, u32 value3)
{
  u8 *dest;
  u8 *src;
  u32 i;
  dest = (u8 *) object;
  src = (u8 *) object2;
  if (src < dest && dest < src + value3)
  {
    for (i = value3; i != 0; i = i - 1)
    {
      dest[(s32) (i - 1)] = src[(s32) (i - 1)];
    }
    return (u32 *) (dest + value3);
  }
  for (i = 0; i != value3; i = i + 1)
  {
    dest[(s32) i] = src[(s32) i];
  }
  return object;
}
