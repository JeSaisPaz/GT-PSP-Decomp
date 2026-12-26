/* GT PSP EBOOT 0x0037c990 - leaf helper */
#include "gen_bulk2_33_j.h"

u32 gen_33_j_0037c990(u32 value)
{
  s8 state;
  s32 offset;
  s32 *handle;
  s32 offset2;
  s32 index;
  s32 offset3;
  GenObj_33_j_0037c990_ptr2 *entry;
  s32 *cursor;
  s32 offset4;
  if (((s32) value) < 0x7b2)
  {
    return 0;
  }
  offset4 = value - 0x7b1;
  if (((s32) (value - 0x7b1)) < 0)
  {
    offset4 = value - 0x7ae;
  }
  offset4 = (((offset4 >> 2) + ((value - 0x7b2) * 0x16d)) - (((s32) (value - 0x76d)) / 100)) + (((s32) (value - 0x641)) / 400);
  entry = (void *) gen_arrs8_004dd1fc;
  state = gen_u8_004dd1fc;
  gen_data_0056ee20 = value;
  do
  {
    if (state == 'J')
    {
      offset2 = offset4 + entry->f_c;
      if (((((value & 3) == 0) && (GenSrem((s32) value, 100) != 0)) || (GenSrem((s32) value, 400) == 0)) && (0x3b < entry->f_c))
      {
        offset2 = offset2 + 1;
      }
    }
    else
      if (state == 'D')
    {
      offset2 = offset4 + entry->f_c;
    }
    else
    {
      offset3 = offset4;
      if ((((value & 3) == 0) && (GenSrem((s32) value, 100) != 0)) || (GenSrem((s32) value, 400) == 0))
      {
        offset2 = entry->f_4;
        handle = gen_arrs32_004935b8;
        index = 1;
        if (offset2 < 2)
          goto label_1;
        cursor = handle;
        label_2:
        do
        {
          offset = *handle;
          index = index + 1;
          handle = ((void *) handle) + 4;
          offset3 = offset3 + offset;
        }
        while (offset2 != index);

      }
      else
      {
        offset2 = entry->f_4;
        index = 1;
        handle = gen_arrs32_00493588;
        if (1 < offset2)
        {
          handle = gen_arrs32_00493588;
          cursor = gen_arrs32_00493588;
          goto label_2;
        }
        label_1:
        index = 1;

        cursor = handle;
      }
      offset2 = entry->f_c - GenSrem(offset3 + 4, 7);
      if (offset2 < 0)
      {
        offset2 = offset2 + 7;
      }
      offset2 = offset2 + (entry->f_8 * 7);
      do
      {
        offset2 = offset2 + (-7);
      }
      while (cursor[index] <= offset2);
      offset2 = offset2 + offset3;
    }
    entry->f_14 = (entry->f_10 + (offset2 * 0x15180)) + entry->f_18;
    entry = ((void *) entry) + 0x1c;
    if (((void *) entry) == gen_arrs8_004dd234)
    {
      gen_u8_004dd234 = (u32) (((s32) gen_data_004dd210) < ((s32) gen_data_004dd22c));
      return 1;
    }
    state = entry->f_0;
  }
  while (1);
}
