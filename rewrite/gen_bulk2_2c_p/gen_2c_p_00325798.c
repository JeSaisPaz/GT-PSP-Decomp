/* GT PSP EBOOT 0x00325798 - leaf helper */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_00325798(void *value, u8 *object2, u32 value3)
{
  GenFrame_00325798 frame;
  u8 word;
  u8 *cursor;
  u8 *cursor2;
  u32 offset;
  while (1)
  {
    gen_callee_0032536c(value, frame.f_50);
    gen_callee_00325348(value);
    if (value3 < 0x41)
      break;
    cursor = object2;
    cursor2 = frame.f_50;
    do
    {
      word = *cursor2;
      cursor2 = cursor2 + 1;
      *cursor = (*cursor) ^ word;
      cursor = cursor + 1;
    }
    while (cursor2 != (((u8 *) frame.f_50) + 0x40));
    object2 = object2 + 0x40;
    value3 = value3 - 0x40;
  }

  offset = 0;
  if (value3 != 0)
  {
    do
    {
      cursor = frame.f_50 + offset;
      offset = offset + 1;
      *object2 = (*object2) ^ (*cursor);
      object2 = object2 + 1;
    }
    while (value3 != offset);
  }
  return;
}
