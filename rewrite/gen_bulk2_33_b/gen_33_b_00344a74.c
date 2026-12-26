/* GT PSP EBOOT 0x00344a74 - leaf helper */
#include "gen_bulk2_33_b.h"

u32 gen_33_b_00344a74(GenObj_33_b_arg0_fab0d9 *object, u32 value2, s32 value3, s32 value4)
{
  GenFrame_00344a74 frame;
  s32 *handle;
  u32 word;
  s32 word2;
  u32 word3;
  s32 word4;
  u32 word5;
  s32 word6;
  GenObj_33_b_00344a74_ptr2 *entry;
  GenObj_33_b_00344a74_ptr3 *entry2;
  GenObj_33_b_00344a74_ptr4 *entry3;
  u32 *handle2;
  GenObj_33_b_00344a74_ptr6 *entry4;
  s32 *handle3;
  word = 1;
  if (object->f_0 == 0)
  {
    gen_callee_0030ac60(frame.f_a0, value2);
    handle = frame.f_120;
    handle2 = frame.f_a0;
    do
    {
      entry3 = (void *) handle2;
      entry = (void *) handle;
      word = entry3->f_4;
      word3 = entry3->f_8;
      word5 = entry3->f_c;
      entry->f_0 = entry3->f_0;
      handle2 = ((void *) entry3) + 0x10;
      entry->f_4 = word;
      entry->f_8 = word3;
      entry->f_c = word5;
      handle = (void *) (&entry->f_10);
    }
    while (handle2 != (frame.f_a0 + 0xc));
    word = *handle2;
    word3 = entry3->f_14;
    entry->f_18 = entry3->f_18;
    entry->f_10 = word;
    entry->f_14 = word3;
    if (value3 == 0)
    {
      value3 = gen_callee_00331da0(frame.f_120[4]);
      object->f_4 = 1;
    }
    else
      if (value4 < frame.f_120[4])
    {
      return 0;
    }
    frame.f_120[1] = frame.f_120[4];
    frame.f_120[0] = value3;
    gen_callee_0030c0d0(frame.f_60, value2, frame.f_120, 1);
    handle = frame.f_e0;
    handle3 = frame.f_60;
    do
    {
      entry4 = (void *) handle3;
      entry2 = (void *) handle;
      word2 = entry4->f_4;
      word4 = entry4->f_8;
      word6 = entry4->f_c;
      entry2->f_0 = entry4->f_0;
      handle3 = ((void *) entry4) + 0x10;
      entry2->f_4 = word2;
      entry2->f_8 = word4;
      entry2->f_c = word6;
      handle = &entry2->f_10;
    }
    while (handle3 != (frame.f_60 + 0xc));
    word2 = *handle3;
    word4 = entry4->f_14;
    entry2->f_18 = entry4->f_18;
    entry2->f_10 = word2;
    entry2->f_14 = word4;
    if (frame.f_e0[0] == 0)
    {
      gen_callee_00344a68(object, value3);
      word = 1;
    }
    else
    {
      word = 0;
    }
  }
  return word;
}
