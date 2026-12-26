/* GT PSP EBOOT 0x00318958 - leaf helper */
#include "gen_bulk2_2c_m.h"

u64 gen_2c_m_00318958(GenObj_2c_m_arg0_287385 *value, u32 value2)
{
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 offset;
  u32 word5;
  u32 word6;
  u8 *cursor;
  u32 word7;
  u32 word8;
  word7 = 0;
  word8 = 0;
  word4 = (u32) value->f_8_u8;
  cursor = GT_LOAD_P(void, value->f_4);
  offset = value->f_c;
  while (value2 != 0)
  {
    if (offset == 0)
    {
      word4 = (u32) (*cursor);
      offset = 8;
      cursor = cursor + 1;
    }
    if (((s32) offset) < ((s32) value2))
    {
      word6 = value2 - offset;
      word5 = 0;
      value2 = offset;
    }
    else
    {
      word5 = offset - value2;
      word6 = 0;
    }
    word3 = 8 - value2;
    word = 0 >> (word3 & 0x1f);
    word2 = word7 << (value2 & 0x1f);
    offset = (0 << ((~word3) & 0x1f)) | (word4 >> (word3 & 0x1f));
    if ((word3 & 0x20) != 0)
    {
      offset = word;
    }
    if ((word3 & 0x20) != 0)
    {
      word = 0;
    }
    word4 = word4 << (value2 & 0x1f);
    word3 = word2;
    word8 = ((word7 >> 1) >> ((~value2) & 0x1f)) | (word8 << (value2 & 0x1f));
    if ((value2 & 0x20) != 0)
    {
      word4 = 0;
      word3 = 0;
      word8 = word2;
    }
    word7 = word3 | offset;
    word8 = word8 | word;
    word4 = word4 & 0xff;
    offset = word5;
    value2 = word6;
  }

  value->f_c = offset;
  GT_STORE_P(value->f_4 , cursor);
  value->f_8 = (s8) word4;
  return (((u64) word8) << 32) | ((u32) word7);
}
