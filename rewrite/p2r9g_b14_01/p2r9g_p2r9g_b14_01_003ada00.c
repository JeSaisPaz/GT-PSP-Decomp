/* GT PSP EBOOT 0x003ada00 - leaf helper */
#include "p2r9g_b14_01.h"
void p2r9g_p2r9g_b14_01_003ada00(void *value, s32 value2, s32 value3, u32 value4, void *object5)
{
  s32 state;
  s32 offset;
  u32 *cursor;
  s32 delta;
  s32 result;
  delta = (value2 * 2) + 2;
  result = value2;
  if (delta < value3)
  {
    do
    {
      cursor = value + (delta * 4);
      state = ((u32 (*)(u32, u32)) object5)(*cursor, cursor[-1]);
      offset = result * 4;
      result = delta;
      if (state != 0)
      {
        result = delta + (-1);
        cursor = value + (result * 4);
      }
      delta = (result * 2) + 2;
      *((u32 *) (offset + value)) = *cursor;
    }
    while (delta < value3);
  }
  if (delta == value3)
  {
    *((u32 *) ((result * 4) + value)) = *((u32 *) (((delta * 4) + value) + (-4)));
    result = delta + (-1);
  }
  FUN_003ad91c(value, result, value2, value4, object5);
  return;
}
