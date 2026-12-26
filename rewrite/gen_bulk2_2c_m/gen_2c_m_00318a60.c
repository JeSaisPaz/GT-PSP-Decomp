/* GT PSP EBOOT 0x00318a60 - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_00318a60(GenObj_2c_m_arg0_251970 *value, u32 value2, u32 value3, s32 value4, u32 value5)
{
  u32 offset;
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 word5;
  u8 word6;
  u32 word7;
  s32 offset2;
  u8 *cursor;
  (void) value2;
  offset = 0x40 - value5;
  word4 = value3 << (offset & 0x1f);
  word5 = ((value3 >> 1) >> ((~offset) & 0x1f)) | (value4 << (offset & 0x1f));
  if ((offset & 0x20) != 0)
  {
    word5 = word4;
  }
  word6 = value->f_8;
  word7 = (u32) word6;
  cursor = GT_LOAD_P(void, value->f_4);
  if ((offset & 0x20) != 0)
  {
    word4 = 0;
  }
  offset2 = value->f_c;
  while (value5 != 0)
  {
    offset = 8 - offset2;
    if (((s32) offset) < ((s32) value5))
    {
      word2 = value5 - offset;
    }
    else
    {
      word2 = 0;
      offset = value5;
    }
    word = offset2 + 0x38;
    word3 = ((word5 << 1) << ((~word) & 0x1f)) | (word4 >> (word & 0x1f));
    if ((word & 0x20) != 0)
    {
      word3 = word5 >> (word & 0x1f);
    }
    word = word4 >> 1;
    word7 = word7 | word3;
    offset2 = offset2 + offset;
    if (offset2 == 8)
    {
      *cursor = (u8) word7;
      offset2 = 0;
      cursor = cursor + 1;
      word7 = 0;
    }
    word6 = (u8) word7;
    word3 = word4 << (offset & 0x1f);
    word4 = word3;
    word5 = (word >> ((~offset) & 0x1f)) | (word5 << (offset & 0x1f));
    value5 = word2;
    if ((offset & 0x20) != 0)
    {
      word4 = 0;
      word5 = word3;
    }
  }

  if (offset2 != 0)
  {
    *cursor = word6;
  }
  value->f_c = offset2;
  GT_STORE_P(value->f_4 , cursor);
  value->f_8 = word6;
  return;
}
