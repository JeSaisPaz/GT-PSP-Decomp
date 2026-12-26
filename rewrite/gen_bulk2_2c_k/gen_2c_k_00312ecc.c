/* GT PSP EBOOT 0x00312ecc - leaf helper */
#include "gen_bulk2_2c_k.h"

u32 gen_2c_k_00312ecc(GenObj_2c_k_arg0_f7888a *object, GenObj_2c_k_arg1_8c1732 *value2)
{
  GenFrame_00312ecc frame;
  s32 *handle;
  s32 word;
  s32 word2;
  u32 word3;
  s32 word4;
  u32 word5;
  u32 word6;
  GenObj_2c_k_00312ecc_ptr2 *entry;
  GenObj_2c_k_00312ecc_ptr3 *entry2;
  s32 *handle2;
  GenObj_2c_k_00312ecc_ptr5 *entry3;
  GenObj_2c_k_00312ecc_ptr6 *entry4;
  u32 *handle3;
  if (value2->f_7c == 1)
  {
    gen_callee2_00308e58(frame.f_90);
    frame.f_90[4] = 0xffffffff;
    frame.f_90[5] = 0;
    handle = &value2->f_a8;
    handle2 = frame.f_90;
    do
    {
      entry3 = (void *) handle2;
      entry2 = (void *) handle;
      word = entry3->f_4;
      word2 = entry3->f_8;
      word4 = entry3->f_c;
      entry2->f_0 = entry3->f_0;
      handle2 = ((void *) entry3) + 0x10;
      entry2->f_4 = word;
      entry2->f_8 = word2;
      entry2->f_c = word4;
      handle = &entry2->f_10;
    }
    while (handle2 != (frame.f_90 + 0xc));
    word = *handle2;
    word2 = entry3->f_14;
    word5 = 1;
    entry2->f_18 = entry3->f_18;
    entry2->f_10 = word;
    entry2->f_14 = word2;
  }
  else
  {
    GT_LOAD_FN(GenVfn_00312ecc_1, GT_LOAD_P(GenVt_00312ecc_object, object->f_0)->f_ac)(frame.f_50, object, value2);
    handle = frame.f_90;
    handle3 = frame.f_50;
    do
    {
      entry4 = (void *) handle3;
      entry = (void *) handle;
      word5 = entry4->f_4;
      word3 = entry4->f_8;
      word6 = entry4->f_c;
      entry->f_0 = entry4->f_0;
      handle3 = ((void *) entry4) + 0x10;
      entry->f_4 = word5;
      entry->f_8 = word3;
      entry->f_c = word6;
      handle = (void *) (&entry->f_10);
    }
    while (handle3 != (frame.f_50 + 0xc));
    word5 = *handle3;
    word3 = entry4->f_14;
    entry->f_18 = entry4->f_18;
    entry->f_10 = word5;
    entry->f_14 = word3;
    word5 = 0;
    if (frame.f_90[0] == 0)
    {
      handle = &value2->f_a8;
      handle2 = frame.f_90;
      do
      {
        entry3 = (void *) handle2;
        entry2 = (void *) handle;
        word = entry3->f_4;
        word2 = entry3->f_8;
        word4 = entry3->f_c;
        entry2->f_0 = entry3->f_0;
        handle2 = (void *) (((u8 *) entry3) + 16);
        entry2->f_4 = word;
        entry2->f_8 = word2;
        entry2->f_c = word4;
        handle = (void *) (((u8 *) entry2) + 16);
      }
      while (handle2 != (frame.f_90 + 0xc));
      word = *handle2;
      word2 = entry3->f_14;
      word5 = 1;
      entry2->f_18 = entry3->f_18;
      entry2->f_10 = word;
      entry2->f_14 = word2;
    }
    else
    {
      value2->f_a8 = frame.f_90[0];
    }
  }
  return word5;
}
