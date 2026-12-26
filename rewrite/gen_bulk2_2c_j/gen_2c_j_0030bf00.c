/* GT PSP EBOOT 0x0030bf00 - leaf helper */
#include "gen_bulk2_2c_j.h"

u32 *gen_2c_j_0030bf00(u32 *object, u32 value2, u32 value3, GenObj_2c_j_arg3_cd63f9 *object4, u8 value5)
{
  GenFrame_0030bf00 frame;
  u32 *handle;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_2c_j_0030bf00_ptr2 *entry;
  GenObj_2c_j_0030bf00_ptr3 *entry2;
  u32 *handle2;
  frame.f_5c = object4->f_4;
  frame.f_60 = object4->f_0;
  frame.f_58 = 0;
  frame.f_54 = 0;
  gen_callee2_0030b4e0(frame.f_50, value2, value3, &frame.f_60, value5);
  handle = object;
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
  return object;
}
