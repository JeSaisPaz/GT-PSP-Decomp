/* GT PSP EBOOT 0x0036c8c4 - leaf helper */
#include "p2r9g_b13_01.h"
u64 p2r9g_p2r9g_b13_01_0036c8c4(u32 value, u32 value2, u32 value3, u32 value4)
{
  u32 offset;
  s64 word;
  s32 data_word;
  u32 delta;
  u32 distance;
  s32 stride;
  u32 amount;
  u32 adjustment;
  u32 increment;
  u32 shift;
  u32 field_value;
  u32 raw_word;
  if (value4 != 0)
  {
    if (value4 <= value2)
    {
      if (value4 < 0x10000)
      {
        stride = 0;
        data_word = 0;
        if (0xff < value4)
        {
          stride = 8;
          data_word = 8;
        }
      }
      else
      {
        stride = 0x10;
        data_word = 0x10;
        if (0xffffff < value4)
        {
          stride = 0x18;
          data_word = 0x18;
        }
      }
      delta = 0x20 - (stride + ((u32) ((u8) gen_arru8_004926c8[value4 >> data_word])));
      increment = 0x20 - delta;
      if (delta == 0)
      {
        delta = value - value3;
        if ((value4 < value2) || (value3 <= value))
        {
          value2 = (value2 - value4) - ((u32) (value < delta));
        }
        else
        {
          delta = value;
        }
        return (((u64) value2) << 32) | ((u32) delta);
      }
      amount = (value4 << (delta & 0x1f)) | (value3 >> (increment & 0x1f));
      adjustment = value2 >> (increment & 0x1f);
      distance = amount >> 0x10;
      shift = adjustment / distance;
      if (distance == 0)
      {
        GenTrap();
      }
      field_value = (value2 << (delta & 0x1f)) | (value >> (increment & 0x1f));
      value3 = value3 << (delta & 0x1f);
      value = value << (delta & 0x1f);
      offset = (amount & 0xffff) * shift;
      adjustment = ((adjustment % distance) << 0x10) | (field_value >> 0x10);
      if (distance == 0)
      {
        GenTrap();
      }
      raw_word = shift;
      if (adjustment < offset)
      {
        adjustment = adjustment + amount;
        raw_word = shift - 1;
        if (amount <= adjustment)
        {
          if (offset <= adjustment)
          {
            adjustment = adjustment - offset;
            goto label_1;
          }
          raw_word = shift - 2;
          adjustment = adjustment + amount;
        }
      }
      adjustment = adjustment - offset;
      label_1:
      shift = adjustment / distance;

      if (distance == 0)
      {
        GenTrap();
      }
      offset = (amount & 0xffff) * shift;
      adjustment = ((adjustment % distance) << 0x10) | (field_value & 0xffff);
      if (distance == 0)
      {
        GenTrap();
      }
      distance = shift;
      if (adjustment < offset)
      {
        adjustment = adjustment + amount;
        distance = shift - 1;
        if ((amount <= adjustment) && (adjustment < offset))
        {
          adjustment = adjustment + amount;
          distance = shift - 2;
        }
      }
      adjustment = adjustment - offset;
      word = ((u64) (distance | (raw_word << 0x10))) * ((u64) value3);
      distance = (u32) word;
      shift = (u32) (((u64) word) >> 0x20);
      if ((adjustment < shift) || ((adjustment == shift) && (value < distance)))
      {
        value3 = distance - value3;
        word = (((u64) ((shift - amount) - ((u32) (distance < value3)))) << 32) | ((u32) value3);
      }
      amount = value - ((s32) word);
      adjustment = (adjustment - ((s32) (((u64) word) >> 0x20))) - ((u32) (value < amount));
      return (((u64) (adjustment >> (delta & 0x1f))) << 32) | ((u32) ((adjustment << (increment & 0x1f)) | (amount >> (delta & 0x1f))));
    }
    goto label_2;
  }
  if (value2 < value3)
  {
    if (value3 < 0x10000)
    {
      stride = 0;
      data_word = 0;
      if (0xff < value3)
      {
        stride = 8;
        data_word = 8;
      }
    }
    else
    {
      stride = 0x10;
      data_word = 0x10;
      if (0xffffff < value3)
      {
        stride = 0x18;
        data_word = 0x18;
      }
    }
    increment = 0x20 - (stride + ((u32) ((u8) gen_arru8_004926c8[value3 >> data_word])));
    delta = 0;
    if (increment != 0)
    {
      value2 = (value2 << (increment & 0x1f)) | (value >> ((0x20 - increment) & 0x1f));
      value3 = value3 << (increment & 0x1f);
      value = value << (increment & 0x1f);
      delta = increment;
    }
    increment = value3 >> 0x10;
    if (increment == 0)
    {
      GenTrap();
    }
    adjustment = (value3 & 0xffff) * (value2 / increment);
    amount = ((value2 % increment) << 0x10) | (value >> 0x10);
    if (increment == 0)
    {
      GenTrap();
    }
    distance = amount - adjustment;
    if (amount < adjustment)
    {
      amount = amount + value3;
      distance = amount - adjustment;
      if (value3 <= amount)
      {
        if (amount < adjustment)
        {
          amount = amount + value3;
        }
        distance = amount - adjustment;
      }
    }
    if (increment == 0)
    {
      GenTrap();
    }
    adjustment = (value3 & 0xffff) * (distance / increment);
    amount = ((distance % increment) << 0x10) | (value & 0xffff);
    if (increment == 0)
    {
      GenTrap();
    }
    value = amount - adjustment;
    if (amount < adjustment)
    {
      amount = amount + value3;
      value = amount - adjustment;
      if (value3 <= amount)
      {
        if (amount < adjustment)
        {
          amount = amount + value3;
        }
        value = amount - adjustment;
      }
    }
    value = value >> (delta & 0x1f);
    value2 = 0;
    goto label_2;
  }
  if (value3 == 0)
  {
    value3 = 1 * 0;
    GenTrap();
    if (0xffff < value3)
      goto label_3;
    label_4:
    stride = 0;

    data_word = 0;
    if (0xff < value3)
    {
      stride = 8;
      data_word = 8;
    }
  }
  else
  {
    if (value3 < 0x10000)
      goto label_4;
    label_3:
    stride = 0x10;

    data_word = 0x10;
    if (0xffffff < value3)
    {
      stride = 0x18;
      data_word = 0x18;
    }
  }
  delta = 0x20 - (stride + ((u32) ((u8) gen_arru8_004926c8[value3 >> data_word])));
  if (delta == 0)
  {
    value2 = value2 - value3;
    adjustment = value3 >> 0x10;
    increment = value3 & 0xffff;
    delta = 0;
  }
  else
  {
    value3 = value3 << (delta & 0x1f);
    amount = value2 >> ((0x20 - delta) & 0x1f);
    adjustment = value3 >> 0x10;
    if (adjustment == 0)
    {
      GenTrap();
    }
    increment = value3 & 0xffff;
    shift = (value2 << (delta & 0x1f)) | (value >> ((0x20 - delta) & 0x1f));
    distance = increment * (amount / adjustment);
    amount = ((amount % adjustment) << 0x10) | (shift >> 0x10);
    if (adjustment == 0)
    {
      GenTrap();
    }
    value = value << (delta & 0x1f);
    if (amount < distance)
    {
      amount = amount + value3;
      if ((value3 <= amount) && (amount < distance))
      {
        amount = amount + value3;
      }
    }
    if (adjustment == 0)
    {
      GenTrap();
    }
    offset = increment * ((amount - distance) / adjustment);
    value2 = (GenSrem(amount - distance, adjustment) << 0x10) | (shift & 0xffff);
    if (adjustment == 0)
    {
      GenTrap();
    }
    if (value2 < offset)
    {
      value2 = value2 + value3;
      if (value2 < value3)
      {
        value2 = value2 - offset;
      }
      else
      {
        if (value2 < offset)
        {
          value2 = value2 + value3;
        }
        value2 = value2 - offset;
      }
    }
    else
    {
      value2 = value2 - offset;
    }
  }
  if (adjustment == 0)
  {
    GenTrap();
  }
  amount = increment * (value2 / adjustment);
  distance = ((value2 % adjustment) << 0x10) | (value >> 0x10);
  if (adjustment == 0)
  {
    GenTrap();
  }
  shift = distance - amount;
  if (distance < amount)
  {
    distance = distance + value3;
    shift = distance - amount;
    if (value3 <= distance)
    {
      if (distance < amount)
      {
        distance = distance + value3;
      }
      shift = distance - amount;
    }
  }
  if (adjustment == 0)
  {
    GenTrap();
  }
  increment = increment * (shift / adjustment);
  amount = ((shift % adjustment) << 0x10) | (value & 0xffff);
  if (adjustment == 0)
  {
    GenTrap();
  }
  value = amount - increment;
  if (amount < increment)
  {
    amount = amount + value3;
    value = amount - increment;
    if (value3 <= amount)
    {
      if (amount < increment)
      {
        amount = amount + value3;
      }
      value = amount - increment;
    }
  }
  value = value >> (delta & 0x1f);
  value2 = 0;
  label_2:
  return (((u64) value2) << 32) | ((u32) value);

}
