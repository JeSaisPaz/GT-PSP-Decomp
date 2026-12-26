/* GT PSP EBOOT 0x00318e38 - leaf helper */
#include "gen_bulk2_2c_m.h"

u64 gen_2c_m_00318e38(u8 *object)
{
  u32 offset;
  u32 word;
  s32 word2;
  u32 offset2;
  u32 word3;
  u32 offset3;
  u32 offset4;
  u32 offset5;
  u32 offset6;
  offset = 0;
  word2 = 0;
  if ((*object) != 0)
  {
    offset = 0;
    offset4 = 0;
    offset3 = 0;
    word3 = 0;
    offset6 = (u32) (*object);
    do
    {
      offset5 = (offset4 >> 0x19) | (offset << 7);
      word = offset >> 0x19;
      object = object + 1;
      offset = offset5 + offset6;
      offset2 = offset6 + ((offset3 >> 0x18) | (word3 << 8));
      offset4 = ((u32) (offset < offset5)) + (word | (offset4 << 7));
      offset3 = ((u32) (offset2 < offset6)) + ((word3 >> 0x18) | (offset3 << 8));
      word3 = offset2;
      offset6 = (u32) (*object);
    }
    while ((*object) != 0);
    offset = offset2 + offset;
    word2 = (((u32) (offset < offset2)) + offset3) + offset4;
  }
  return (((u64) word2) << 32) | ((u32) offset);
}
