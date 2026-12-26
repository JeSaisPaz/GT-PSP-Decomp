/* GT PSP EBOOT 0x001757c0 - leaf helper */
#include "b05_ui_01.h"
s32 gen_b05_ui_01_001757c0(Arg0Object_d03d33 *value, u32 *object2)
{
  s32 offset;
  value = ((void *) value) + 0x190;
  offset = 0;
  do
  {
    if (value->s32_c == 0)
    {
      if (((void *) (&value->s32_c)) == object2)
      {
        return offset;
      }
      FUN_8cdc_00257ad8(&value->s32_c, *object2);
      return offset;
    }
    offset = offset + 1;
    value = ((void *) value) + 4;
  }
  while (offset != 4);
  return -1;
}
