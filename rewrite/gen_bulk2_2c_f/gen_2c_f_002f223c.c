/* GT PSP EBOOT 0x002f223c - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002f223c(GenObj_2c_f_arg0_1c85ed *value, GenObj_2c_f_arg1_0ac038 *object2, u32 *object3, s32 value4)
{
  GenFrame_002f223c frame;
  u16 word;
  u32 word2;
  s32 word3;
  u32 *handle;
  GenObj_2c_f_002f223c_tmp3 *entry;
  u32 offset;
  u32 *handle2;
  void *handle3;
  u32 word4;
  if (GT_LOAD_P(GenObj_2c_f_002f223c_tmp3, value->f_9c) == 0)
  {
    return;
  }
  gen_callee_0043bbf0(frame.f_40, 0);
  if (object3 != 0)
  {
    handle2 = object3 + (value4 * 7);
    if (object3 == handle2)
    {
      word = value->f_98;
      goto label_1;
    }
    offset = *object3;
    while (1)
    {
      entry = GT_LOAD_P(GenObj_2c_f_002f223c_tmp3, value->f_9c);
      handle = object3 + 1;
      object3 = object3 + 7;
      frame.f_40[((s32) offset) >> 5] = frame.f_40[((s32) offset) >> 5] | (1 << (offset & 0x1f));
      gen_callee_002f1ce4(((void *) object2) + ((offset * 8) * 4), ((void *) entry) + (offset * 0x80), handle);
      if (handle2 == object3)
        break;
      offset = *object3;
    }

  }
  word = value->f_98;
  label_1:
  entry = GT_LOAD_P(GenObj_2c_f_002f223c_tmp3, value->f_9c);

  handle3 = ((void *) entry) + (((u32) word) * 0x80);
  offset = 0;
  for (; entry != handle3; entry = ((void *) entry) + 0x80)
  {
    word3 = ((s32) offset) >> 5;
    word2 = offset & 0x1f;
    offset = offset + 1;
    if ((((frame.f_40[word3] >> word2) ^ 1) & 1) != 0)
    {
      gen_callee_002f16d8(&frame.f_50, ((void *) entry) + 0x40, ((void *) entry) + 0x5c, entry->f_c);
      object2->f_0 = frame.f_50;
      object2->f_4 = frame.f_4c;
      object2->f_8 = frame.f_48;
      object2->f_c = frame.f_44;
      object2->f_10 = entry->f_50;
      object2->f_14 = entry->f_54;
      word4 = entry->f_58;
      object2->f_1c = 0;
      object2->f_18 = word4;
    }
    object2 = ((GenObj_2c_f_arg1_0ac038 *) ((void *) object2 + 0x20));
  }

  return;
}
