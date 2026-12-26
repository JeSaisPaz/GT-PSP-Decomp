/* GT PSP EBOOT 0x00249fb4 - leaf helper */
#include "r4u_io.h"

u32 r4u_io_00249fb4(u32 value, R4uObj_00249fb4_object2 *object2)
{
  u32 word;
  u32 word2;
  u32 offset;
  u8 *cursor;
  s32 offset2;
  (void) value;
  cursor = GT_LOAD_P(void, object2->f_0);
  word = 0;
  offset2 = 8;
  do
  {
    offset = (u32) (*cursor);
    cursor = cursor + 1;
    offset2 = offset2 + (-1);
    GT_STORE_P(object2->f_0 , cursor);
    word2 = offset - 0x30;
    if (9 < (offset - 0x30))
    {
      word2 = offset - 0x57;
      if ((5 < (offset - 0x61)) && ((word2 = 0xf, (offset - 0x41) < 6)))
      {
        word2 = offset - 0x37;
      }
    }
    word = (word << 4) | (word2 & 0xf);
  }
  while (offset2 != 0);
  return word;
}
