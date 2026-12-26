/* GT PSP EBOOT 0x0024b580 - leaf helper */
#include "r4u_props.h"

s32 r4u_props_0024b580(void)
{
  u16 *handle;
  u16 word;
  u16 *cursor;
  s32 offset;
  s32 offset2;
  offset2 = 0;
  if (0 < ((s32) r4u_data_004db56c))
  {
    cursor = r4u_arru16_004db572;
    offset = 0;
    do
    {
      word = *cursor;
      handle = cursor + (-1);
      offset = offset + 1;
      cursor = cursor + 3;
      offset2 = offset2 + (((u32) word) - ((u32) (*handle)));
    }
    while (((u32) offset) != r4u_data_004db56c);
  }
  return offset2;
}
