/* GT PSP EBOOT 0x002f855c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_002f855c(u32 value, s32 value2, s32 value3, u32 value4)
{
  GenFrame_002f855c frame;
  u32 result;
  s32 word;
  s32 word2;
  u32 word3;
  s32 word4;
  u32 word5;
  s32 *handle;
  GenObj_2c_retry_002f855c_ptr3 *entry;
  GenObj_2c_retry_002f855c_ptr3 *entry2;
  GenObj_2c_retry_002f855c_ptr4 *entry3;
  GenObj_2c_retry_002f855c_ptr5 *entry4;
  u32 *handle2;
  s32 *handle3;
  gen_callee_7dc598_00333640(frame.f_2a0, gen_str_004b0ac4, value2, value3);
  gen_callee_e159df_00308e58(frame.f_2e0);
  result = gen_callee_b6f245_00331f60(frame.f_2a0);
  gen_callee_2463f4_0030b6f0(frame.f_a0, value4, frame.f_2a0, result);
  handle = frame.f_320;
  handle3 = frame.f_a0;
  do
  {
    entry2 = (void *) handle3;
    entry = (void *) handle;
    word = entry2->f_4;
    word2 = entry2->f_8;
    word4 = entry2->f_c;
    entry->f_0 = entry2->f_0;
    handle3 = &entry2->f_10;
    entry->f_4 = word;
    entry->f_8 = word2;
    entry->f_c = word4;
    handle = &entry->f_10;
  }
  while (handle3 != (((void *) frame.f_a0) + 0xc));
  word = *handle3;
  word2 = entry2->f_14;
  entry->f_18 = entry2->f_18;
  entry->f_10 = word;
  entry->f_14 = word2;
  handle = frame.f_320;
  handle3 = frame.f_2e0;
  do
  {
    entry2 = (void *) handle3;
    entry = (void *) handle;
    word = entry->f_4;
    word2 = entry->f_8;
    word4 = entry->f_c;
    entry2->f_0 = entry->f_0;
    handle = &entry->f_10;
    entry2->f_4 = word;
    entry2->f_8 = word2;
    entry2->f_c = word4;
    handle3 = &entry2->f_10;
  }
  while (handle != (((void *) frame.f_320) + 0xc));
  word = *handle;
  word2 = entry->f_14;
  entry2->f_18 = entry->f_18;
  entry2->f_10 = word;
  entry2->f_14 = word2;
  result = 0;
  if (frame.f_2e0[0] == 0)
  {
    gen_callee_aabad6_0030af1c(frame.f_60, value4, value, (value2 * value3) * 0xc);
    handle = frame.f_360;
    handle2 = frame.f_60;
    do
    {
      entry4 = (void *) handle2;
      entry3 = (void *) handle;
      result = entry4->f_4;
      word3 = entry4->f_8;
      word5 = entry4->f_c;
      entry3->f_0 = entry4->f_0;
      handle2 = ((void *) entry4) + 0x10;
      entry3->f_4 = result;
      entry3->f_8 = word3;
      entry3->f_c = word5;
      handle = (void *) (&entry3->f_10);
    }
    while (handle2 != (((void *) frame.f_60) + 0xc));
    result = *handle2;
    word3 = entry4->f_14;
    entry3->f_18 = entry4->f_18;
    entry3->f_10 = result;
    entry3->f_14 = word3;
    handle = frame.f_360;
    handle3 = frame.f_2e0;
    do
    {
      entry2 = (void *) handle3;
      entry = (void *) handle;
      word = entry->f_4;
      word2 = entry->f_8;
      word4 = entry->f_c;
      entry2->f_0 = entry->f_0;
      handle = ((void *) entry) + 16;
      entry2->f_4 = word;
      entry2->f_8 = word2;
      entry2->f_c = word4;
      handle3 = ((void *) entry2) + 16;
    }
    while (handle != (((void *) frame.f_360) + 0xc));
    word = *handle;
    word2 = entry->f_14;
    entry2->f_18 = entry->f_18;
    entry2->f_10 = word;
    entry2->f_14 = word2;
    result = 1;
    if (frame.f_2e0[0] != 0)
    {
      result = 0;
    }
  }
  return result;
}
