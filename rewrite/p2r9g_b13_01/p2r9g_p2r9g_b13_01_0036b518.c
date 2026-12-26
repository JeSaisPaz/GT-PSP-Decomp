/* GT PSP EBOOT 0x0036b518 - leaf helper */
#include "p2r9g_b13_01.h"
u64 p2r9g_p2r9g_b13_01_0036b518(u32 value, u32 value2, u32 value3, u32 value4)
{
  s32 offset;
  s32 delta;
  u32 distance;
  u32 word;
  u32 stride;
  u32 amount;
  u32 adjustment;
  u32 increment;
  u32 state;
  u32 shift;
  u32 size;
  state = 0;
  if (((s32) value2) < 0)
  {
    value = -value;
    value2 = (-((u32) (value != 0))) - value2;
    state = 0xffffffff;
  }
  if (((s32) value4) < 0)
  {
    value4 = (-((u32) ((-value3) != 0))) - value4;
    state = ~state;
    value3 = -value3;
  }
  if (value4 != 0)
  {
    if (value4 <= value2)
    {
      if (value4 < 0x10000)
      {
        delta = 0;
        offset = 0;
        if (0xff < value4)
        {
          delta = 8;
          offset = 8;
        }
      }
      else
      {
        delta = 0x10;
        offset = 0x10;
        if (0xffffff < value4)
        {
          delta = 0x18;
          offset = 0x18;
        }
      }
      amount = 0x20 - (delta + ((u32) ((u8) gen_arru8_004926c8[value4 >> offset])));
      if (amount != 0)
      {
        stride = 0x20 - amount;
        size = (value4 << (amount & 0x1f)) | (value3 >> (stride & 0x1f));
        increment = value2 >> (stride & 0x1f);
        distance = size >> 0x10;
        adjustment = increment / distance;
        if (distance == 0)
        {
          GenTrap();
        }
        word = (value2 << (amount & 0x1f)) | (value >> (stride & 0x1f));
        stride = (size & 0xffff) * adjustment;
        increment = ((increment % distance) << 0x10) | (word >> 0x10);
        if (distance == 0)
        {
          GenTrap();
        }
        shift = adjustment;
        if (increment < stride)
        {
          increment = increment + size;
          shift = adjustment - 1;
          if (increment < size)
            goto label_1;
          if (increment < stride)
          {
            shift = adjustment - 2;
            increment = increment + size;
            goto label_1;
          }
          increment = increment - stride;
        }
        else
        {
          label_1:
          increment = increment - stride;

        }
        stride = increment / distance;
        if (distance == 0)
        {
          GenTrap();
        }
        adjustment = (size & 0xffff) * stride;
        increment = ((increment % distance) << 0x10) | (word & 0xffff);
        if (distance == 0)
        {
          GenTrap();
        }
        distance = stride;
        if (increment < adjustment)
        {
          increment = increment + size;
          distance = stride - 1;
          if ((size <= increment) && (increment < adjustment))
          {
            increment = increment + size;
            distance = stride - 2;
          }
        }
        distance = distance | (shift << 0x10);
        if (((((u64) (increment - adjustment)) << 32) | ((u32) (value << (amount & 0x1f)))) < (((u64) distance) * ((u64) (value3 << (amount & 0x1f)))))
        {
          distance = distance - 1;
          amount = 0;
        }
        else
        {
          amount = 0;
        }
        goto label_2;
      }
      if ((value4 < value2) || (value3 <= value))
      {
        distance = 1;
        amount = 0;
        goto label_2;
      }
    }
    distance = 0;
    amount = 0;
    goto label_2;
  }
  if (value2 < value3)
  {
    if (value3 < 0x10000)
    {
      delta = 0;
      offset = 0;
      if (0xff < value3)
      {
        offset = 8;
        delta = 8;
      }
    }
    else
    {
      offset = 0x10;
      delta = 0x10;
      if (0xffffff < value3)
      {
        offset = 0x18;
        delta = 0x18;
      }
    }
    amount = 0x20 - (offset + ((u32) ((u8) gen_arru8_004926c8[value3 >> delta])));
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
    distance = ((value2 % amount) << 0x10) | (value >> 0x10);
    if (amount == 0)
    {
      GenTrap();
    }
    size = stride;
    if (distance < increment)
    {
      distance = distance + value3;
      size = stride - 1;
      if ((value3 <= distance) && (distance < increment))
      {
        size = stride - 2;
        distance = distance + value3;
      }
    }
    stride = (distance - increment) / amount;
    if (amount == 0)
    {
      GenTrap();
    }
    adjustment = (value3 & 0xffff) * stride;
    increment = (GenSrem(distance - increment, amount) << 0x10) | (value & 0xffff);
    if (amount == 0)
    {
      GenTrap();
    }
    distance = stride;
    if (increment < adjustment)
    {
      increment = value3 + increment;
      distance = stride - 1;
      if ((value3 <= increment) && (increment < adjustment))
      {
        distance = stride - 2;
      }
    }
    distance = distance | (size << 0x10);
    amount = 0;
    goto label_2;
  }
  if (value3 == 0)
  {
    value3 = 1 * 0;
    GenTrap();
    if (value3 < 0x10000)
      goto label_3;
    label_4:
    delta = 0x10;

    offset = 0x10;
    if (0xffffff < value3)
    {
      delta = 0x18;
      offset = 0x18;
    }
  }
  else
  {
    if (0xffff < value3)
      goto label_4;
    label_3:
    delta = 0;

    offset = 0;
    if (0xff < value3)
    {
      delta = 8;
      offset = 8;
    }
  }
  amount = 0x20 - (delta + ((u32) ((u8) gen_arru8_004926c8[value3 >> offset])));
  if (amount == 0)
  {
    value2 = value2 - value3;
    stride = value3 >> 0x10;
    increment = value3 & 0xffff;
    amount = 1;
  }
  else
  {
    value3 = value3 << (amount & 0x1f);
    distance = value2 >> ((0x20 - amount) & 0x1f);
    stride = value3 >> 0x10;
    size = distance / stride;
    if (stride == 0)
    {
      GenTrap();
    }
    increment = value3 & 0xffff;
    adjustment = (value2 << (amount & 0x1f)) | (value >> ((0x20 - amount) & 0x1f));
    value = value << (amount & 0x1f);
    amount = increment * size;
    distance = ((distance % stride) << 0x10) | (adjustment >> 0x10);
    if (stride == 0)
    {
      GenTrap();
    }
    word = size;
    if (distance < amount)
    {
      distance = distance + value3;
      word = size - 1;
      if (distance < value3)
        goto label_5;
      if (distance < amount)
      {
        word = size - 2;
        distance = distance + value3;
        goto label_5;
      }
      distance = distance - amount;
    }
    else
    {
      label_5:
      distance = distance - amount;

    }
    size = distance / stride;
    if (stride == 0)
    {
      GenTrap();
    }
    shift = increment * size;
    value2 = ((distance % stride) << 0x10) | (adjustment & 0xffff);
    if (stride == 0)
    {
      GenTrap();
    }
    amount = size;
    if (value2 < shift)
    {
      value2 = value2 + value3;
      amount = size - 1;
      if ((value3 <= value2) && (value2 < shift))
      {
        amount = size - 2;
        value2 = value2 + value3;
      }
    }
    value2 = value2 - shift;
    amount = amount | (word << 0x10);
  }
  distance = value2 / stride;
  if (stride == 0)
  {
    GenTrap();
  }
  size = increment * distance;
  adjustment = ((value2 % stride) << 0x10) | (value >> 0x10);
  if (stride == 0)
  {
    GenTrap();
  }
  word = distance;
  if (adjustment < size)
  {
    adjustment = adjustment + value3;
    word = distance - 1;
    if ((value3 <= adjustment) && (adjustment < size))
    {
      word = distance - 2;
      adjustment = adjustment + value3;
    }
  }
  shift = (adjustment - size) / stride;
  if (stride == 0)
  {
    GenTrap();
  }
  size = (GenSrem(adjustment - size, stride) << 0x10) | (value & 0xffff);
  if (stride == 0)
  {
    GenTrap();
  }
  distance = shift;
  if (size < (increment * shift))
  {
    size = value3 + size;
    distance = shift - 1;
    if ((value3 <= size) && (size < (increment * shift)))
    {
      distance = shift - 2;
    }
  }
  distance = distance | (word << 0x10);
  label_2:
  if (state != 0)
  {
    distance = -distance;
    amount = (-((u32) (distance != 0))) - amount;
  }

  return (((u64) amount) << 32) | ((u32) distance);
}
