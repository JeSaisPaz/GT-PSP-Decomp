/* GT PSP EBOOT 0x002e0814 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002e0814(GenObj_2c_d_arg0_296f22 *value, u32 value2, s32 value3, s32 value4, s32 value5, u32 value6, s32 value7, s32 value8, s32 value9, u32 value10, s32 value11)
{
  GenFrame_002e0814 frame;
  u8 word;
  s32 word2;
  s32 word3;
  u8 word4;
  u8 word5;
  if (value4 < 0x80)
  {
    word2 = value4;
  }
  else
  {
    word2 = 0x7f;
  }
  if (value4 < 0)
  {
    word2 = 0;
  }
  word = value5 < 0;
  if (0xf < value5)
  {
    value5 = 0xf;
  }
  if (word)
  {
    value5 = 0;
  }
  word4 = ((s32) value6) < 0;
  if (0xf < ((s32) value6))
  {
    value6 = 0xf;
  }
  if (word4)
  {
    value6 = 0;
  }
  if (value8 < 0)
  {
    word3 = 6;
    if (value7 != 1)
    {
      word3 = 2;
    }
  }
  else
  {
    word3 = 4;
    if (value7 != 1)
    {
      word3 = 0;
    }
    value8 = -value8;
  }
  word5 = ((s32) value10) < 0;
  if (0x1f < ((s32) value10))
  {
    value10 = 0x1f;
  }
  if (word5)
  {
    value10 = 0;
  }
  frame.f_50 = 0x10;
  frame.f_48 = (((((u32) (value3 == 1)) << 0xf) | (word2 << 8)) | (value5 << 4)) | value6;
  frame.f_44 = (((word3 << 0xd) | ((value8 + 0x7f) * 0x40)) | (((u32) (value9 == 1)) << 5)) | value10;
  frame.f_4c = value2;
  if (value11 == 0)
  {
    gen_callee_002e45e8((s32) value->f_1a, &frame.f_50);
  }
  else
  {
    gen_callee_002e0568(value, &frame.f_50);
  }
  return;
}
