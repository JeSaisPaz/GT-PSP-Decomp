/* GT PSP EBOOT 0x00322d0c - leaf helper */
#include "p2r5_b12_00.h"
s32 p2r5_p2r5_b12_00_00322d0c(void *value, s32 value2, s32 value3)
{
  LocalView_p2r5_b12_00_00322d0c_ptr2 *object_ptr;
  s16 word;
  s32 state;
  s32 status;
  u32 mode;
  LocalView_p2r5_b12_00_00322d0c_ptr2 *item_ptr;
  item_ptr = (value3 * 0x10) + value;
  mode = item_ptr->u32_0;
  if ((value2 < 0) || ((object_ptr = value + (value2 * 0x10), status = value2, mode < object_ptr->u32_0)))
  {
    word = (s16) value2;
    value2 = value3;
  }
  else
  {
    while (1)
    {
      word = object_ptr->s16_6;
      state = (s32) word;
      object_ptr = value + (state * 0x10);
      if ((state < 0) || (mode < object_ptr->u32_0))
        break;
      status = state;
    }

    if (status < 0)
    {
      value2 = value3;
    }
    else
    {
      *((s16 *) (((status * 0x10) + value) + 6)) = (s16) value3;
    }
  }
  item_ptr->s16_6 = word;
  return value2;
}
