/* GT PSP EBOOT 0x003d7740 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003d7740(void *value, s32 value2, u32 value3, u32 value4)
{
  s32 count;
  s32 half;
  s32 i;
  LocalView_p2r9g_b15_00_003d7740_ptr *object_ptr;
  (void) value3;
  count = (s32) ((u32) value2 - (u32) (__INTPTR_TYPE__) value);
  if (0xf < count)
  {
    half = (count >> 3) - 2;
    half = half / 2;
    object_ptr = (LocalView_p2r9g_b15_00_003d7740_ptr *) ((u8 *) value + half * 8);
    i = 0;
    while (1)
    {
      FUN_003d7668(value, (u32) (half - i), (void *) ((__INTPTR_TYPE__) (count >> 3)), value4, object_ptr->u32_0, object_ptr->u32_4);
      object_ptr = (LocalView_p2r9g_b15_00_003d7740_ptr *) ((u8 *) object_ptr - 8);
      if (i == half)
        break;
      i = i + 1;
    }
  }
  return;
}
