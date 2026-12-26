/* GT PSP EBOOT 0x000a7884 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000a7884_op(GenObj_rem_arg0_878cb1 *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_000a7884 frame;
  s8 state;
  GenObj_rem_000a7884_tmp *entry;
  u32 word;
  s32 index;
  s32 chosen;
  GenObj_rem_000a7884_tmp3 *entry2;
  s32 offset;
  GenObj_rem_000a7884_tmp5 *entry3;
  GenObj_rem_000a7884_tmp6 *entry4;
  float fvalue;
  entry4 = ((void *) value) + 0x284;
  entry3 = ((void *) value) + 0x64;
  offset = 8;
  frame.f_40 = value->f_74;
  frame.f_34 = value->f_78;
  entry = (void *) entry3;
  entry2 = (void *) entry4;
  frame.f_3c = frame.f_34;
  frame.f_38 = frame.f_40;
  do
  {
    fvalue = entry->f_10;
    if (fvalue < frame.f_40)
    {
      frame.f_40 = fvalue;
    }
    if (frame.f_38 < fvalue)
    {
      frame.f_38 = fvalue;
    }
    fvalue = entry->f_14;
    if (fvalue < frame.f_34)
    {
      frame.f_34 = fvalue;
    }
    if (frame.f_3c < fvalue)
    {
      frame.f_3c = fvalue;
    }
    fvalue = entry->f_18;
    if (fvalue < frame.f_40)
    {
      frame.f_40 = fvalue;
    }
    if (frame.f_38 < fvalue)
    {
      frame.f_38 = fvalue;
    }
    fvalue = entry->f_1c;
    if (fvalue < frame.f_34)
    {
      frame.f_34 = fvalue;
    }
    if (frame.f_3c < fvalue)
    {
      frame.f_3c = fvalue;
    }
    offset = offset + (-1);
    entry->f_24 = 0;
    entry->f_28 = 0x40000000;
    entry = ((void *) entry) + 0x44;
    entry2->f_1d = 0;
    entry2->f_20 = 0x40000000;
    entry2 = ((void *) entry2) + 0x28;
  }
  while (offset != 0);
  frame.f_3c = GenNegF(frame.f_3c);
  frame.f_34 = GenNegF(frame.f_34);
  frame.f_28 = value->f_10;
  frame.f_30 = value3;
  frame.f_2c = value4;
  frame.f_24 = value2;
  gen_callee_12037f_000a75d0(&frame.f_40, gen_code_000a7d7c, value);
  fvalue = 2.0f;
  index = 0;
  chosen = -1;
  do
  {
    if (entry3->f_24 == '\0')
    {
      state = entry4->f_1d;
    }
    else
    {
      state = entry4->f_1d;
      if ((entry3->f_20 == 0) && (entry3->f_28 < fvalue))
      {
        chosen = index;
        fvalue = entry3->f_28;
      }
    }
    entry3 = ((void *) entry3) + 0x44;
    if ((state != '\0') && (entry4->f_20 < fvalue))
    {
      chosen = index + 8;
      fvalue = entry4->f_20;
    }
    index = index + 1;
    entry4 = ((void *) entry4) + 0x28;
  }
  while (index != 8);
  word = 0;
  if (0 <= chosen)
  {
    value->f_3c8 = GenAddF(value->f_4, GenMulF(fvalue, GenSubF(value->f_18, value->f_4)));
    if (chosen < 8)
    {
      value->f_3e8_s32 = chosen;
      value->f_43a = 1;
      entry2 = (GenObj_rem_000a7884_tmp3 *) (((void *) value) + (chosen * 0x44) + 0x80);
      value->f_3ec = *((u32 *) (((void *) value) + (chosen * 0x44) + 0x98));
      value->f_3e0 = GenBitsF32((u32) entry2->f_10);
      value->f_3e4 = GenBitsF32((u32) entry2->f_14);
      if (value->f_3e8_s32 < 4)
      {
        word = 1;
        value->f_43c = 1;
      }
      else
      {
        word = 1;
        value->f_43d = 1;
      }
    }
    else
    {
      value->f_43b = 1;
      value->f_3dc_s32 = chosen - 8;
      if ((u32) (chosen - 8) < 3)
      {
        value->f_43c = 1;
      }
      word = 1;
      if ((u32) (value->f_3dc_s32 - 4) < 3)
      {
        value->f_43d = 1;
      }
    }
  }
  return word;
}
