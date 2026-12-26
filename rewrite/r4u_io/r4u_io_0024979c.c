/* GT PSP EBOOT 0x0024979c - leaf helper */
#include "r4u_io.h"

void r4u_io_0024979c(R4uObj_0024979c_value *value, s8 *object2, u32 value3, u32 value4_word, u32 value5_word)
{
  u8 value4 = (u8) value4_word;
  u8 value5 = (u8) value5_word;
  u32 state;
  s8 state2;
  u8 word;
  s8 *cursor;
  u32 word2;
  s32 offset;
  u32 word3;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float line_height;
  word3 = value->f_3c;
  value->f_34_u32 = 0;
  value->f_38_u32 = 0;
  if (value5 == '\0')
  {
    r4u_callee_00248f6c(value);
    r4u_callee_0024cab8(value, value->f_3c);
  }
  word2 = value->f_58;
  if ((word2 & 0x100) == 0)
  {
    fvalue2 = value->f_2c;
    r4u_callee_00248fcc(value, object2, value3, value4, value5);
    if (0.0f < value->f_28)
    {
      r4u_callee_00249764(value);
      fvalue3 = value->f_50;
    }
    else
    {
      fvalue3 = value->f_50;
    }
    value->f_34 = fvalue3 - value->f_48;
    value->f_38 = value->f_2c - fvalue2;
  }
  else
  {
    fvalue2 = 1.0f;
    offset = 1;
    if ((word2 & 0x200) != 0)
    {
      offset = 0;
      fvalue2 = 0.0f;
      if (object2 != 0)
      {
        offset = 1;
        cursor = object2;
        while (1)
        {
          state2 = *cursor;
          cursor = cursor + 1;
          if (state2 == '\0')
            break;
          offset = offset + ((u32) (state2 == '\n'));
        }

        fvalue2 = (float) offset;
      }
    }
    word = value->f_58_u8;
    fvalue3 = value->f_24 * 11.5f;
    line_height = (value->f_68 + 14.0f) * value->f_24;
    fvalue2 = line_height * fvalue2;
    value->f_38 = fvalue2;
    if ((word & 0xc) == 0)
    {
      value->f_2c = fvalue3;
    }
    else
    {
      state = (word & 0xf) >> 2;
      fvalue = value->f_54 - value->f_4c;
      if (state == 1)
      {
        value->f_2c = fvalue3 + ((fvalue - fvalue2) * 0.5f);
      }
      else
        if (state == 2)
      {
        value->f_2c = fvalue3 + (fvalue - fvalue2);
      }
    }
    if ((word & 3) == 0)
    {
      value->f_28_u32 = 0;
      r4u_callee_00248fcc(value, object2, value3, value4, value5);
      value->f_34_u32 = value->f_28_u32;
    }
    else
      if ((word2 & 0x200) == 0)
    {
      r4u_callee_00248fec(line_height, value, object2, value3, value4, value5);
    }
    else
    {
      r4u_callee_002490e8(line_height, value, object2, value3, offset, value4, value5);
    }
  }
  if (value5 == '\0')
  {
    r4u_callee_00248f7c(value);
    value->f_3c = word3;
  }
  return;
}
