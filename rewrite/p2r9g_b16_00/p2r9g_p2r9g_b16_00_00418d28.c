/* GT PSP EBOOT 0x00418d28 - leaf helper */
#include "p2r9g_b16_00.h"
s32 *p2r9g_p2r9g_b16_00_00418d28(s32 *object, s32 value2, s32 *object3)
{
  s32 offset;
  s32 index;
  offset = (value2 - ((s32) ((__INTPTR_TYPE__) object))) >> 2;
  index = (value2 - ((s32) ((__INTPTR_TYPE__) object))) >> 3;
  if (0 < offset)
  {
    do
    {
      offset = (offset - index) + (-1);
      if (object[index] < (*object3))
      {
        object = (s32 *) ((((u8 *) object) + (index * 4)) + 4);
      }
      else
      {
        offset = index;
      }
      index = offset >> 1;
    }
    while (0 < offset);
  }
  return object;
}
