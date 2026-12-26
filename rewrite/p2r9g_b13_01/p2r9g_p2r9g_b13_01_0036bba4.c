/* GT PSP EBOOT 0x0036bba4 - leaf helper */
#include "p2r9g_b13_01.h"
u64 p2r9g_p2r9g_b13_01_0036bba4(u32 value, u32 value2, u32 value3, u32 value4)
{
  Frame_0036bba4 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u32 offset;
  s64 word;
  s32 delta;
  u32 distance;
  u32 stride;
  s32 amount;
  u32 adjustment;
  u32 increment;
  u32 shift;
  u32 size;
  u32 data_word;
  u32 field_value;
  s32 state;
  state = 0;
  if (((s32) value2) < 0)
  {
    value = -value;
    value2 = (-((u32) (value != 0))) - value2;
    state = -1;
  }
  if (((s32) value4) < 0)
  {
    value4 = (-((u32) ((-value3) != 0))) - value4;
    value3 = -value3;
  }
  if (value4 != 0)
  {
    frame.slot_2c = value2;
    if (value2 < value4)
      goto label_1;
    if (value4 < 0x10000)
    {
      amount = 0;
      delta = 0;
      if (0xff < value4)
      {
        amount = 8;
        delta = 8;
      }
    }
    else
    {
      amount = 0x10;
      delta = 0x10;
      if (0xffffff < value4)
      {
        amount = 0x18;
        delta = 0x18;
      }
    }
    distance = 0x20 - (amount + ((u32) ((u8) gen_arru8_004926c8[value4 >> delta])));
    shift = 0x20 - distance;
    if (distance == 0)
    {
      if ((value4 < value2) || (value3 <= value))
      {
        frame.slot_2c = (value2 - value4) - ((u32) (value < (value - value3)));
        value = value - value3;
      }
      goto label_1;
    }
    stride = (value4 << (distance & 0x1f)) | (value3 >> (shift & 0x1f));
    increment = value2 >> (shift & 0x1f);
    adjustment = stride >> 0x10;
    size = increment / adjustment;
    if (adjustment == 0)
    {
      GenTrap();
    }
    field_value = (value2 << (distance & 0x1f)) | (value >> (shift & 0x1f));
    value = value << (distance & 0x1f);
    value3 = value3 << (distance & 0x1f);
    offset = (stride & 0xffff) * size;
    increment = ((increment % adjustment) << 0x10) | (field_value >> 0x10);
    if (adjustment == 0)
    {
      GenTrap();
    }
    data_word = size;
    if (increment < offset)
    {
      increment = increment + stride;
      data_word = size - 1;
      if (increment < stride)
        goto label_2;
      if (increment < offset)
      {
        data_word = size - 2;
        increment = increment + stride;
        goto label_2;
      }
      increment = increment - offset;
    }
    else
    {
      label_2:
      increment = increment - offset;

    }
    size = increment / adjustment;
    if (adjustment == 0)
    {
      GenTrap();
    }
    offset = (stride & 0xffff) * size;
    increment = ((increment % adjustment) << 0x10) | (field_value & 0xffff);
    if (adjustment == 0)
    {
      GenTrap();
    }
    adjustment = size;
    if (increment < offset)
    {
      increment = increment + stride;
      adjustment = size - 1;
      if ((stride <= increment) && (increment < offset))
      {
        increment = increment + stride;
        adjustment = size - 2;
      }
    }
    increment = increment - offset;
    word = ((u64) (adjustment | (data_word << 0x10))) * ((u64) value3);
    size = (u32) word;
    adjustment = (u32) (((u64) word) >> 0x20);
    if ((increment < adjustment) || ((increment == adjustment) && (value < size)))
    {
      value3 = size - value3;
      word = (((u64) ((adjustment - stride) - ((u32) (size < value3)))) << 32) | ((u32) value3);
    }
    adjustment = value - ((s32) word);
    frame.slot_2c = (increment - ((s32) (((u64) word) >> 0x20))) - ((u32) (value < adjustment));
    value = (frame.slot_2c << (shift & 0x1f)) | (adjustment >> (distance & 0x1f));
    frame.slot_2c = frame.slot_2c >> (distance & 0x1f);
    goto label_1;
  }
  if (value2 < value3)
  {
    if (value3 < 0x10000)
    {
      amount = 0;
      delta = 0;
      if (0xff < value3)
      {
        delta = 8;
        amount = 8;
      }
    }
    else
    {
      delta = 0x10;
      amount = 0x10;
      if (0xffffff < value3)
      {
        delta = 0x18;
        amount = 0x18;
      }
    }
    shift = 0x20 - (delta + ((u32) ((u8) gen_arru8_004926c8[value3 >> amount])));
    distance = 0;
    if (shift != 0)
    {
      value2 = (value2 << (shift & 0x1f)) | (value >> ((0x20 - shift) & 0x1f));
      value3 = value3 << (shift & 0x1f);
      value = value << (shift & 0x1f);
      distance = shift;
    }
    shift = value3 >> 0x10;
    if (shift == 0)
    {
      GenTrap();
    }
    increment = (value3 & 0xffff) * (value2 / shift);
    adjustment = ((value2 % shift) << 0x10) | (value >> 0x10);
    if (shift == 0)
    {
      GenTrap();
    }
    stride = adjustment - increment;
    if (adjustment < increment)
    {
      adjustment = adjustment + value3;
      stride = adjustment - increment;
      if (value3 <= adjustment)
      {
        if (adjustment < increment)
        {
          adjustment = adjustment + value3;
        }
        stride = adjustment - increment;
      }
    }
    if (shift == 0)
    {
      GenTrap();
    }
    increment = (value3 & 0xffff) * (stride / shift);
    adjustment = ((stride % shift) << 0x10) | (value & 0xffff);
    if (shift == 0)
    {
      GenTrap();
    }
    frame.slot_30 = adjustment - increment;
    if (adjustment < increment)
    {
      adjustment = adjustment + value3;
      frame.slot_30 = adjustment - increment;
      if (value3 <= adjustment)
      {
        if (adjustment < increment)
        {
          adjustment = adjustment + value3;
        }
        frame.slot_30 = adjustment - increment;
      }
    }
    frame.slot_30 = frame.slot_30 >> (distance & 0x1f);
  }
  else
  {
    if (value3 == 0)
    {
      value3 = 1 * 0;
      GenTrap();
      if (0xffff < value3)
        goto label_3;
      label_4:
      amount = 0;

      delta = 0;
      if (0xff < value3)
      {
        amount = 8;
        delta = 8;
      }
    }
    else
    {
      if (value3 < 0x10000)
        goto label_4;
      label_3:
      amount = 0x10;

      delta = 0x10;
      if (0xffffff < value3)
      {
        amount = 0x18;
        delta = 0x18;
      }
    }
    distance = 0x20 - (amount + ((u32) ((u8) gen_arru8_004926c8[value3 >> delta])));
    if (distance == 0)
    {
      value2 = value2 - value3;
      increment = value3 >> 0x10;
      shift = value3 & 0xffff;
      distance = 0;
    }
    else
    {
      value3 = value3 << (distance & 0x1f);
      adjustment = value2 >> ((0x20 - distance) & 0x1f);
      increment = value3 >> 0x10;
      if (increment == 0)
      {
        GenTrap();
      }
      shift = value3 & 0xffff;
      size = (value2 << (distance & 0x1f)) | (value >> ((0x20 - distance) & 0x1f));
      stride = shift * (adjustment / increment);
      adjustment = ((adjustment % increment) << 0x10) | (size >> 0x10);
      if (increment == 0)
      {
        GenTrap();
      }
      value = value << (distance & 0x1f);
      if (adjustment < stride)
      {
        adjustment = adjustment + value3;
        if ((value3 <= adjustment) && (adjustment < stride))
        {
          adjustment = adjustment + value3;
        }
      }
      if (increment == 0)
      {
        GenTrap();
      }
      offset = shift * ((adjustment - stride) / increment);
      value2 = (GenSrem(adjustment - stride, increment) << 0x10) | (size & 0xffff);
      if (increment == 0)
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
    if (increment == 0)
    {
      GenTrap();
    }
    adjustment = shift * (value2 / increment);
    stride = ((value2 % increment) << 0x10) | (value >> 0x10);
    if (increment == 0)
    {
      GenTrap();
    }
    size = stride - adjustment;
    if (stride < adjustment)
    {
      stride = stride + value3;
      size = stride - adjustment;
      if (value3 <= stride)
      {
        if (stride < adjustment)
        {
          stride = stride + value3;
        }
        size = stride - adjustment;
      }
    }
    if (increment == 0)
    {
      GenTrap();
    }
    shift = shift * (size / increment);
    adjustment = ((size % increment) << 0x10) | (value & 0xffff);
    if (increment == 0)
    {
      GenTrap();
    }
    frame.slot_30 = adjustment - shift;
    if (adjustment < shift)
    {
      adjustment = adjustment + value3;
      frame.slot_30 = adjustment - shift;
      if (value3 <= adjustment)
      {
        if (adjustment < shift)
        {
          adjustment = adjustment + value3;
        }
        frame.slot_30 = adjustment - shift;
      }
    }
    frame.slot_30 = frame.slot_30 >> (distance & 0x1f);
  }
  frame.slot_2c = 0;
  value = frame.slot_30;
  label_1:
  if (state == 0)
  {
    return (((u64) frame.slot_2c) << 32) | ((u32) value);
  }

  return (((u64) ((-((u32) ((-value) != 0))) - frame.slot_2c)) << 32) | ((u32) (-value));
}
