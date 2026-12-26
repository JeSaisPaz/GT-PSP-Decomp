/* GT PSP EBOOT 0x00061ff4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00061ff4(GenObj_front_06_arg0_9a90ee *value)
{
  GenFrame_00061ff4 frame;
  GenObj_front_06_00061ff4_tmp *entry;
  s32 state;
  u32 word;
  u8 result;
  u32 word2;
  if (value->f_8 == 0)
  {
    return;
  }
  if (value->f_18 == '\0')
  {
    return;
  }
  if (value->f_4 == 0)
  {
    return;
  }
  if (value->f_19 == '\0')
  {
    state = gen_callee_8083bc_000da9cc(value->f_8);
    if (state == 0)
    {
      state = gen_callee_e921d6_000d5ccc(value->f_8_u32);
      if (state == 0)
      {
        state = 0;
      }
      else
      {
        state = 1;
      }
    }
    else
      if (value->f_24 == '\0')
    {
      state = 0;
    }
    else
    {
      state = 1;
    }
    value->f_1c = 0;
    result = 0;
    value->f_20 = 0;
    goto label_1;
  }
  entry = gen_callee_187594_00127b10(gt_ptr_from_u32((u32) value->f_4));
  word = entry->f_20;
  state = -(((s32) ((word & (word ^ value->f_1c)) << 0x18)) >> 0x1f);
  word2 = entry->f_28;
  if (state == 0)
  {
    label_2:
    result = 0;

  }
  else
  {
    entry = gen_callee_971cd8_000da9cc(value->f_8_u32);
    if (entry == 0)
    {
      entry = gen_callee_54b633_000d5ccc(value->f_8_u32);
      if (entry == 0)
      {
        result = 1;
      }
      else
      {
        result = 0;
      }
    }
    else
    {
      if (value->f_24 != '\0')
        goto label_2;
      result = 1;
    }
  }
  value->f_1c = word;
  value->f_20 = word2;
  label_1:
  if ((state != 0) && ((state = gen_callee_876039_000d60bc(gt_ptr_from_u32(value->f_8_u32)), state != 0)))
  {
    state = gen_callee_8083bc_000da9cc(value->f_8_u32);
    if (state == 0)
    {
      gen_callee_6f9c4f_000d3744(value->f_8_u32, result);
      state = value->f_10;
    }
    else
    {
      gen_callee_88c605_00061f7c(value, result);
      state = value->f_10;
    }
    if (state != 0)
    {
      frame.f_c0[0] = 0;
      frame.f_b8 = result;
      frame.f_b7 = gen_callee_8083bc_000da9cc(value->f_8_u32);
      gen_callee_117165_fixd9fd84_0008f6a4(GT_LOAD_P(void, value->f_10_ptr), frame.f_c0);
    }
  }

  return;
}
