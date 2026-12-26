/* GT PSP EBOOT 0x000c311c - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"

s32 r2_rem_000c311c_op(u32 value, GenObj_rem_arg1_00cc53 *object2, GenObj_rem_arg2_5eebbe *object3)
{
  GenFrame_000c311c frame = {0};
  s32 offset;
  GenObj_rem_000c311c_tmp2 *entry;
  GenObj_rem_000c311c_tmp3 *entry2;
  u32 word;
  void *handle;
  void *handle2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  (void) value;
  frame.f_50 = 0;
  frame.f_4c = 0;
  if ((object3->f_0 & 2) != 0)
  {
    object3->f_20 = 0xffffffff;
    object3->f_24 = 0xffffffff;
    object3->f_18 = 0xffffffff;
    object3->f_1c = 0xffffffff;
  }
  fvalue = (float) GT_LOAD_FN(GenVfn_000c311c_1, GT_LOAD_P(GenVt_000c311c_object2, object2->f_0)->f_14)(object2, object2, object3);
  fvalue4 = (float) object3->f_10;
  if (fvalue4 < 0.0f)
  {
    fvalue4 = fvalue4 + fvalue;
  }
  else
    if (fvalue <= fvalue4)
  {
    fvalue4 = fvalue4 - fvalue;
  }
  gen_callee_000c10b8(frame.f_3c, object2, object3->f_8);
  if ((object3->f_0 & 0x40) == 0)
  {
    offset = gen_callee3_000c2b34(fvalue4, frame.f_3c, GT_LOAD_P(void, object3->f_c), &frame.f_50, &frame.f_4c);
  }
  else
  {
    offset = gen_callee_000c2cb8(fvalue4, frame.f_3c, GT_LOAD_P(void, object3->f_c), &frame.f_50, &frame.f_4c);
  }
  entry = gen_callee_000c10c4(frame.f_3c, frame.f_4c);
  entry2 = gen_callee_000c10c4(frame.f_3c, frame.f_50);
  if (offset == 2)
  {
    fvalue3 = fvalue4 - entry->f_14;
    fvalue6 = (fvalue + entry2->f_14) - entry->f_14;
  }
  else
    if (offset == 3)
  {
    fvalue3 = fvalue4 - entry->f_14;
    fvalue6 = entry2->f_14 - entry->f_14;
  }
  else
  {
    if (offset != 1)
    {
      return -1;
    }
    fvalue3 = (fvalue4 + fvalue) - entry->f_14;
    fvalue6 = (fvalue + entry2->f_14) - entry->f_14;
  }
  offset = -1;
  if (0.0f < fvalue6)
  {
    fvalue2 = (float) gen_callee2_000c26e4(fvalue4, fvalue3 / fvalue6, fvalue6, object2, entry, entry2);
    fvalue2 = fvalue6 * fvalue2;
    fvalue4 = entry->f_2c;
    fvalue5 = (float) object3->f_14;
    fvalue3 = (fvalue4 * (fvalue6 - fvalue2)) / fvalue6;
    if (fvalue3 < fvalue5)
    {
      offset = 0;
      frame.f_4c = frame.f_50;
      entry = (void *) entry2;
      fvalue4 = fvalue3;
      while (1)
      {
        frame.f_50 = frame.f_4c + 1;
        fvalue5 = fvalue5 - fvalue4;
        if (frame.f_3c[0] <= frame.f_50)
        {
          frame.f_50 = 0;
        }
        entry2 = gen_callee_000c10c4(frame.f_3c, frame.f_50);
        if (frame.f_50 == 0)
        {
          fvalue6 = (fvalue + entry2->f_14) - entry->f_14;
        }
        else
        {
          fvalue6 = entry2->f_14 - entry->f_14;
        }
        offset = offset + 1;
        fvalue4 = entry->f_2c;
        if (offset == 1000)
        {
          fvalue2 = 0.0f;
          goto label_1;
        }
        if (fvalue5 <= fvalue4)
          break;
        frame.f_4c = frame.f_50;
        entry = (void *) entry2;
      }

      fvalue2 = 0.0f;
      fvalue5 = fvalue6 * fvalue5;
    }
    else
    {
      fvalue5 = fvalue6 * fvalue5;
    }
    fvalue2 = fvalue2 + (fvalue5 / fvalue4);
    label_1:
    word = object3->f_0;

    if ((word & 5) != 0)
    {
      handle = ((void *) object3) + 0x28;
      handle2 = &frame.f_48;
      if ((word & 1) == 0)
      {
        handle = 0;
      }
      if ((word & 4) == 0)
      {
        handle2 = 0;
      }
      gen_callee2_000c24ac(fvalue2 / fvalue6, entry, entry2, handle, handle2);
      word = object3->f_0;
      if ((word & 4) != 0)
      {
        gen_callee2_003458ac(frame.f_48, &frame.f_44, &frame.f_40);
        word = object3->f_0;
        object3->f_38 = gt_fpu_from_bits(frame.f_40);
        object3->f_34 = -frame.f_44;
        object3->f_3c = 0;
      }
    }
    offset = frame.f_4c;
    if ((word & 2) != 0)
    {
      word = entry->f_3c;
      object3->f_18 = entry->f_38;
      object3->f_1c = word;
      word = entry2->f_3c;
      object3->f_20 = entry2->f_38;
      object3->f_24 = word;
    }
  }
  return offset;
}
