/* GT PSP EBOOT 0x002f5010 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f5010(GenObj_2c_g_arg0_f1a6ff *value)
{
  GenFrame_002f5010 frame;
  s16 state;
  u16 result;
  void *cursor;
  s32 offset;
  s32 offset2;
  cursor = gen_callee2_002f3fec(value);
  if (cursor == 0)
  {
    if (value->f_4c == 0)
    {
      cursor = (void *) GT_LOAD_P(void, value->f_48_ptr);
    }
    else
    {
      gen_callee_002f89f4(gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x4c))));
      cursor = (void *) GT_LOAD_P(void, value->f_48_ptr);
    }
    if (cursor == 0)
    {
      state = value->f_2c;
    }
    else
    {
      gen_callee_002f3b0c(cursor, gen_data_004dca00);
      state = value->f_2c;
    }
    if (state == 0)
    {
      state = value->f_1c;
    }
    else
    {
      offset = 0;
      cursor = 0;
      do
      {
        offset = offset + 1;
        gen_callee_002f8e8c(value->f_88 + cursor, value->f_4c_u32);
        cursor = cursor + 0x28;
      }
      while (offset < ((s32) ((u32) value->f_2c_u16)));
      state = value->f_1c;
    }
    if (state == 0)
    {
      state = value->f_18;
    }
    else
    {
      offset = 0;
      cursor = 0;
      do
      {
        offset = offset + 1;
        gen_callee_002f8e54(value->f_44 + cursor, value->f_48, value->f_4c_u32, gen_data_004dca00);
        cursor = cursor + 0x18;
      }
      while (offset < ((s32) ((u32) value->f_1c_u16)));
      state = value->f_18;
    }
    if (state == 0)
    {
      cursor = GT_LOAD_P(void, value->f_38);
    }
    else
    {
      offset = 0;
      cursor = 0;
      do
      {
        offset = offset + 1;
        gen_callee_002f7d90(value->f_40 + cursor, value->f_4c_u32);
        cursor = cursor + 0x30;
      }
      while (offset < ((s32) ((u32) value->f_18_u16)));
      cursor = GT_LOAD_P(void, value->f_38);
    }
    if (cursor == 0)
    {
      cursor = GT_LOAD_P(void, value->f_a8);
    }
    else
      if (value->f_14 == 0)
    {
      cursor = GT_LOAD_P(void, value->f_a8);
    }
    else
    {
      offset2 = 0;
      offset = 0;
      while (1)
      {
        gen_callee_002f49b4(cursor + offset, value->f_40 + (((u32) (*((u16 *) ((cursor + offset) + 2)))) * 0x30), value->f_94);
        offset2 = offset2 + 1;
        offset = offset + 0x30;
        if (((s32) ((u32) value->f_14_u16)) <= offset2)
          break;
        cursor = GT_LOAD_P(void, value->f_38);
      }

      cursor = GT_LOAD_P(void, value->f_a8);
    }
    if (cursor == 0)
    {
      cursor = GT_LOAD_P(void, value->f_84);
    }
    else
      if (value->f_14 == 0)
    {
      cursor = GT_LOAD_P(void, value->f_84);
    }
    else
    {
      offset = 0;
      while (1)
      {
        gen_callee2_0034f7b4(cursor + (offset * 0x20));
        offset = offset + 1;
        if (((s32) ((u32) value->f_14_u16)) <= offset)
          break;
        cursor = GT_LOAD_P(void, value->f_a8);
      }

      cursor = GT_LOAD_P(void, value->f_84);
    }
    if (cursor != 0)
    {
      gen_callee_002f4eb4(value, 0);
    }
    if (value->f_9c != 0)
    {
      gen_callee_0034a648(frame.f_60);
      result = value->f_8c;
      gen_callee_0034a734(frame.f_a0, frame.f_60);
      gen_callee_002f1bf0(value, result, frame.f_a0);
    }
    value->f_e = value->f_e | 0x8000;
  }
  return;
}
