/* GT PSP EBOOT 0x0036c2b4 - leaf helper */
#include "p2r9g_b13_01.h"
u64 p2r9g_p2r9g_b13_01_0036c2b4(u32 value, u32 value2, u32 value3, u32 value4)
{
  s32 word;
  s32 offset;
  u32 delta;
  u32 distance;
  u32 data_word;
  u32 stride;
  u32 amount;
  u32 adjustment;
  u32 increment;
  u32 shift;
  if (value4 != 0)
  {
    if (value2 < value4)
    {
      return 0;
    }
    if (value4 < 0x10000)
    {
      offset = 0;
      word = 0;
      if (0xff < value4)
      {
        offset = 8;
        word = 8;
      }
    }
    else
    {
      offset = 0x10;
      word = 0x10;
      if (0xffffff < value4)
      {
        offset = 0x18;
        word = 0x18;
      }
    }
    amount = 0x20 - (offset + ((u32) ((u8) gen_arru8_004926c8[value4 >> word])));
    if (amount == 0)
    {
      if ((value4 < value2) || (value3 <= value))
      {
        return 1;
      }
      return 0;
    }
    stride = 0x20 - amount;
    shift = (value4 << (amount & 0x1f)) | (value3 >> (stride & 0x1f));
    increment = value2 >> (stride & 0x1f);
    delta = shift >> 0x10;
    adjustment = increment / delta;
    if (delta == 0)
    {
      GenTrap();
    }
    data_word = (value2 << (amount & 0x1f)) | (value >> (stride & 0x1f));
    stride = (shift & 0xffff) * adjustment;
    increment = ((increment % delta) << 0x10) | (data_word >> 0x10);
    if (delta == 0)
    {
      GenTrap();
    }
    distance = adjustment;
    if (increment < stride)
    {
      increment = increment + shift;
      distance = adjustment - 1;
      if (shift <= increment)
      {
        if (stride <= increment)
        {
          increment = increment - stride;
          goto label_1;
        }
        distance = adjustment - 2;
        increment = increment + shift;
      }
    }
    increment = increment - stride;
    label_1:
    stride = increment / delta;

    if (delta == 0)
    {
      GenTrap();
    }
    adjustment = (shift & 0xffff) * stride;
    increment = ((increment % delta) << 0x10) | (data_word & 0xffff);
    if (delta == 0)
    {
      GenTrap();
    }
    delta = stride;
    if (increment < adjustment)
    {
      increment = increment + shift;
      delta = stride - 1;
      if ((shift <= increment) && (increment < adjustment))
      {
        increment = increment + shift;
        delta = stride - 2;
      }
    }
    delta = delta | (distance << 0x10);
    if (((((u64) (increment - adjustment)) << 32) | ((u32) (value << (amount & 0x1f)))) < (((u64) delta) * ((u64) (value3 << (amount & 0x1f)))))
    {
      return (u64) (delta - 1);
    }
    return (u64) delta;
  }
  if (value2 < value3)
  {
    if (value3 < 0x10000)
    {
      offset = 0;
      word = 0;
      if (0xff < value3)
      {
        offset = 8;
        word = 8;
      }
    }
    else
    {
      offset = 0x10;
      word = 0x10;
      if (0xffffff < value3)
      {
        offset = 0x18;
        word = 0x18;
      }
    }
    amount = 0x20 - (offset + ((u32) ((u8) gen_arru8_004926c8[value3 >> word])));
    if (amount != 0)
    {
      value2 = (value2 << (amount & 0x1f)) | (value >> ((0x20 - amount) & 0x1f));
      value = value << (amount & 0x1f);
      value3 = value3 << (amount & 0x1f);
    }
    amount = value3 >> 0x10;
    stride = value2 / amount;
    if (amount == 0)
    {
      GenTrap();
    }
    increment = (value3 & 0xffff) * stride;
    delta = ((value2 % amount) << 0x10) | (value >> 0x10);
    if (amount == 0)
    {
      GenTrap();
    }
    shift = stride;
    if (delta < increment)
    {
      delta = delta + value3;
      shift = stride - 1;
      if ((value3 <= delta) && (delta < increment))
      {
        shift = stride - 2;
        delta = delta + value3;
      }
    }
    stride = (delta - increment) / amount;
    if (amount == 0)
    {
      GenTrap();
    }
    adjustment = (value3 & 0xffff) * stride;
    increment = (GenSrem(delta - increment, amount) << 0x10) | (value & 0xffff);
    if (amount == 0)
    {
      GenTrap();
    }
    amount = stride;
    if (increment < adjustment)
    {
      increment = value3 + increment;
      amount = stride - 1;
      if ((value3 <= increment) && (increment < adjustment))
      {
        amount = stride - 2;
      }
    }
    return (u64) (amount | (shift << 0x10));
  }
  if (value3 == 0)
  {
    value3 = 1 * 0;
    GenTrap();
    if (0xffff < value3)
      goto label_2;
    label_3:
    offset = 0;

    word = 0;
    if (0xff < value3)
    {
      offset = 8;
      word = 8;
    }
  }
  else
  {
    if (value3 < 0x10000)
      goto label_3;
    label_2:
    offset = 0x10;

    word = 0x10;
    if (0xffffff < value3)
    {
      offset = 0x18;
      word = 0x18;
    }
  }
  amount = 0x20 - (offset + ((u32) ((u8) gen_arru8_004926c8[value3 >> word])));
  if (amount == 0)
  {
    value2 = value2 - value3;
    stride = value3 >> 0x10;
    increment = value3 & 0xffff;
    amount = 1;
    goto label_4;
  }
  value3 = value3 << (amount & 0x1f);
  delta = value2 >> ((0x20 - amount) & 0x1f);
  stride = value3 >> 0x10;
  shift = delta / stride;
  if (stride == 0)
  {
    GenTrap();
  }
  increment = value3 & 0xffff;
  adjustment = (value2 << (amount & 0x1f)) | (value >> ((0x20 - amount) & 0x1f));
  value = value << (amount & 0x1f);
  amount = increment * shift;
  delta = ((delta % stride) << 0x10) | (adjustment >> 0x10);
  if (stride == 0)
  {
    GenTrap();
  }
  data_word = shift;
  if (delta < amount)
  {
    delta = delta + value3;
    data_word = shift - 1;
    if (delta < value3)
      goto label_5;
    if (delta < amount)
    {
      data_word = shift - 2;
      delta = delta + value3;
      goto label_5;
    }
    delta = delta - amount;
  }
  else
  {
    label_5:
    delta = delta - amount;

  }
  shift = delta / stride;
  if (stride == 0)
  {
    GenTrap();
  }
  distance = increment * shift;
  value2 = ((delta % stride) << 0x10) | (adjustment & 0xffff);
  if (stride == 0)
  {
    GenTrap();
  }
  amount = shift;
  if (value2 < distance)
  {
    value2 = value2 + value3;
    amount = shift - 1;
    if ((value3 <= value2) && (value2 < distance))
    {
      amount = shift - 2;
      value2 = value2 + value3;
    }
  }
  value2 = value2 - distance;
  amount = amount | (data_word << 0x10);
  label_4:
  delta = value2 / stride;

  if (stride == 0)
  {
    GenTrap();
  }
  shift = increment * delta;
  adjustment = ((value2 % stride) << 0x10) | (value >> 0x10);
  if (stride == 0)
  {
    GenTrap();
  }
  data_word = delta;
  if (adjustment < shift)
  {
    adjustment = adjustment + value3;
    data_word = delta - 1;
    if ((value3 <= adjustment) && (adjustment < shift))
    {
      data_word = delta - 2;
      adjustment = adjustment + value3;
    }
  }
  delta = (adjustment - shift) / stride;
  if (stride == 0)
  {
    GenTrap();
  }
  shift = (GenSrem(adjustment - shift, stride) << 0x10) | (value & 0xffff);
  if (stride == 0)
  {
    GenTrap();
  }
  stride = delta;
  if (shift < (increment * delta))
  {
    shift = value3 + shift;
    stride = delta - 1;
    if ((value3 <= shift) && (shift < (increment * delta)))
    {
      stride = delta - 2;
    }
  }
  return (((u64) amount) << 32) | ((u32) (stride | (data_word << 0x10)));
}
