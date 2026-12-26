/* GT PSP EBOOT 0x004206e4 - leaf helper */
#include "p2r9g_b16_00.h"
u32 p2r9g_p2r9g_b16_00_004206e4(s32 *object, void *value2, u32 value3, u32 value4)
{
  u8 *aux_ptr;
  s32 offset;
  u32 delta;
  u32 *temp_ptr;
  void *cursor;
  cursor = (void *) ((__INTPTR_TYPE__) (*object));
  if ((*((s32 *) (cursor + (-0xc)))) == 0)
  {
    label_1:
    delta = 0xffffffff;

  }
  else
  {
    delta = (*((s32 *) (cursor + (-0xc)))) - 1;
    if (delta <= value3)
    {
      value3 = delta;
    }
    offset = 0;
    delta = value3;
    while (1)
    {
      temp_ptr = (void *) FUN_b62f_00375998(value2, (s32) (*((s8 *) (cursor + (s32) delta))), value4);
      offset = offset + 1;
      if (temp_ptr == 0)
        break;
      delta = delta - 1;
      if ((value3 + 1) == offset)
        goto label_1;
      cursor = (void *) ((__INTPTR_TYPE__) (*object));
    }

  }
  return delta;
}
