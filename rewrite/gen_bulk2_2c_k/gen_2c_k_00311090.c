/* GT PSP EBOOT 0x00311090 - leaf helper */
#include "gen_bulk2_2c_k.h"

s32 gen_2c_k_00311090(GenObj_2c_k_arg0_8cc0b6 *object, GenObj_2c_k_arg1_df777b *value2)
{
  GenFrame_00311090 frame;
  u32 *handle;
  u32 result;
  u32 result2;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_2c_k_00311090_ptr2 *entry;
  GenObj_2c_k_00311090_ptr3 *entry2;
  u32 result3;
  s32 state;
  u32 *handle2;
  s32 state2;
  GenObj_2c_k_00311090_tmp9 *entry3;
  u32 result4;
  entry3 = GT_LOAD_P(GenObj_2c_k_00311090_tmp9, value2->f_8);
  result4 = entry3->f_50;
  state = entry3->f_7c;
  result = gen_callee_00313a98(result4);
  if (state == 0)
  {
    GT_LOAD_FN(GenVfn_00311090_1, GT_LOAD_P(GenVt_00311090_object, object->f_0)->f_ac)(frame.f_60, object, entry3);
    handle = frame.f_a0;
    handle2 = frame.f_60;
    do
    {
      entry2 = (void *) handle2;
      entry = (void *) handle;
      result2 = entry2->f_4;
      word2 = entry2->f_8;
      word3 = entry2->f_c;
      entry->f_0 = entry2->f_0;
      handle2 = ((void *) entry2) + 0x10;
      entry->f_4 = result2;
      entry->f_8 = word2;
      entry->f_c = word3;
      handle = &entry->f_10;
    }
    while (handle2 != (frame.f_60 + 0xc));
    result2 = *handle2;
    word2 = entry2->f_14;
    entry->f_18 = entry2->f_18;
    entry->f_10 = result2;
    entry->f_14 = word2;
    handle = (void *) (&entry3->f_a8);
    handle2 = frame.f_a0;
    do
    {
      entry2 = (void *) handle2;
      entry = (void *) handle;
      result2 = entry2->f_4;
      word2 = entry2->f_8;
      word3 = entry2->f_c;
      entry->f_0 = entry2->f_0;
      handle2 = ((void *) entry2) + 0x10;
      entry->f_4 = result2;
      entry->f_8 = word2;
      entry->f_c = word3;
      handle = &entry->f_10;
    }
    while (handle2 != (frame.f_a0 + 0xc));
    result2 = *handle2;
    word2 = entry2->f_14;
    entry->f_18 = entry2->f_18;
    entry->f_10 = result2;
    entry->f_14 = word2;
    if (entry3->f_a8 != 0)
    {
      state2 = -1;
      goto label_1;
    }
    result3 = 1;
    result2 = 0;
  }
  else
  {
    state2 = -1;
    if (state != 1)
      goto label_1;
    word = entry3->f_94;
    result3 = 3;
    if ((word & 2) == 0)
    {
      result3 = 2;
    }
    if ((word & 1) != 0)
    {
      result3 = result3 | 0x200;
    }
    if ((word & 4) != 0)
    {
      result3 = result3 | 0x400;
    }
    if ((word & 8) != 0)
    {
      result3 = result3 | 0x100;
    }
    result2 = 0x1a4;
    if ((word & 0x10) != 0)
    {
      result3 = result3 | 0x800;
    }
  }
  state2 = gen_callee_0032fc0c(result, result3, result2);
  label_1:
  gen_callee_00313aa8(result4);

  if (state2 < 0)
  {
    result = gen_callee_0031430c(state2);
    value2->f_4 = result;
  }
  else
  {
    gen_callee_0030c65c(object, value2);
    value2->f_10 = state2;
  }
  return state2;
}
