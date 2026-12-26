/* GT PSP EBOOT 0x00375998 - leaf helper */
#include "p2r9g_b13_01.h"
Arg0Object_a419c8 *p2r9g_p2r9g_b13_01_00375998(Arg0Object_a419c8 *object, u32 value2, u32 value3)
{
  s32 offset;
  LocalView_p2r9g_b13_01_00375998_ptr *object_ptr;
  u32 word;
  value2 = value2 & 0xff;
  if ((3 < value3) && ((offset = 0, (((u32) ((__UINTPTR_TYPE__) object)) & 3) == 0)))
  {
    word = 0;
    do
    {
      offset = offset + 1;
      word = value2 + (word * 0x100);
    }
    while (offset != 4);
    do
    {
      if (((((*(const u32 *) ((const void *) object) ^ word) + 0xfefefeff) & (~(*(const u32 *) ((const void *) object) ^ word))) & 0x80808080) != 0)
      {
        if (value2 == ((u8) object->u8_0))
        {
          return object;
        }
        offset = 1;
        object_ptr = (void *) object;
        while (object_ptr = (LocalView_p2r9g_b13_01_00375998_ptr *) (((u8 *) object_ptr) + 1), offset != 4)
        {
          offset = offset + 1;
          if (value2 == object_ptr->u8_0)
          {
            return (void *) object_ptr;
          }
        }

      }
      value3 = value3 - 4;
      object = ((void *) object) + 4;
    }
    while (3 < value3);
  }
  if (value3 != 0)
  {
    if (value2 == ((u8) object->u8_0))
    {
      return object;
    }
    offset = 0;
    while (object = (Arg0Object_a419c8 *) (((u8 *) object) + 1), offset != (value3 - 1))
    {
      offset = offset + 1;
      if (value2 == object->u8_0)
      {
        return object;
      }
    }

  }
  return 0;
}
