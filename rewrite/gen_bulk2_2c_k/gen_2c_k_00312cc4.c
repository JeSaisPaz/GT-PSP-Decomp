/* GT PSP EBOOT 0x00312cc4 - leaf helper */
#include "gen_bulk2_2c_k.h"

void gen_2c_k_00312cc4(GenObj_2c_k_arg0_9e22a7 *object, u8 *value2)
{
  GenFrame_00312cc4 frame;
  u32 *handle;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_2c_k_00312cc4_ptr2 *entry;
  GenObj_2c_k_00312cc4_ptr3 *entry2;
  u32 *handle2;
  GT_LOAD_FN(GenVfn_00312cc4_1, GT_LOAD_P(GenVt_00312cc4_object, object->f_0)->f_ac)(frame.f_50, object, value2);
  handle = frame.f_90;
  handle2 = frame.f_50;
  do
  {
    entry2 = (void *) handle2;
    entry = (void *) handle;
    word = entry2->f_4;
    word2 = entry2->f_8;
    word3 = entry2->f_c;
    entry->f_0 = entry2->f_0;
    handle2 = ((void *) entry2) + 0x10;
    entry->f_4 = word;
    entry->f_8 = word2;
    entry->f_c = word3;
    handle = &entry->f_10;
  }
  while (handle2 != (frame.f_50 + 0xc));
  word = *handle2;
  word2 = entry2->f_14;
  entry->f_18 = entry2->f_18;
  entry->f_10 = word;
  entry->f_14 = word2;
  handle = (void *) (value2 + 0xa8);
  handle2 = frame.f_90;
  do
  {
    entry2 = (void *) handle2;
    entry = (void *) handle;
    word = entry2->f_4;
    word2 = entry2->f_8;
    word3 = entry2->f_c;
    entry->f_0 = entry2->f_0;
    handle2 = ((void *) entry2) + 0x10;
    entry->f_4 = word;
    entry->f_8 = word2;
    entry->f_c = word3;
    handle = &entry->f_10;
  }
  while (handle2 != (frame.f_90 + 0xc));
  word = *handle2;
  word2 = entry2->f_14;
  entry->f_18 = entry2->f_18;
  entry->f_10 = word;
  entry->f_14 = word2;
  return;
}
