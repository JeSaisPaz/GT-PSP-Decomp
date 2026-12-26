/* GT PSP EBOOT 0x0024b4d8 - leaf helper */
#include "r4u_props.h"

void r4u_props_0024b4d8(void)
{
  s32 state;
  s16 *cursor;
  s32 offset;
  s16 offset2;
  state = r4u_data_004db56c;
  if (0 < ((s32) r4u_data_004db56c))
  {
    cursor = r4u_arrs16_004db574;
    offset2 = 0;
    offset = 0;
    do
    {
      offset = offset + 1;
      *cursor = offset2;
      offset2 = offset2 + (cursor[-1] - cursor[-2]);
      cursor = cursor + 3;
    }
    while (offset != state);
  }
  return;
}
