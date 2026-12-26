/* GT PSP EBOOT 0x00354ad0 - leaf helper */
#include "gen_bulk2_33_e.h"

u32 gen_33_e_00354ad0(u32 value_word, u32 value2_word, u32 value3_word, u32 value4_word)
{
  u8 value = (u8) value_word;
  u8 value2 = (u8) value2_word;
  u8 value3 = (u8) value3_word;
  u8 value4 = (u8) value4_word;
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  word4 = 0xff;
  word2 = 0xff00;
  if (value == '\0')
  {
    word4 = 0;
  }
  if (value2 == '\0')
  {
    word2 = 0;
  }
  word = 0xff0000;
  if (value3 == '\0')
  {
    word = 0;
  }
  word3 = 0xff000000;
  if (value4 == '\0')
  {
    word3 = 0;
  }
  return gen_callee_00354aa0(((word3 | word) | word4) | word2);
}
