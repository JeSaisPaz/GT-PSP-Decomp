/* GT PSP EBOOT 0x0030b920 - leaf helper */
#include "gen_bulk2_2c_j.h"

u32 *gen_2c_j_0030b920(u32 *object, u32 value2, void *object3, void *object4, u32 value5)
{
  GenFrame_0030b920 frame;
  u32 *handle;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_2c_j_0030b920_ptr2 *entry;
  GenObj_2c_j_0030b920_ptr3 *entry2;
  u32 *handle2;
  u32 address[4];
  address[0] = 0;
  address[1] = 0;
  address[2] = 0;
  address[3] = 0;
  gen_callee_0030b264(frame.f_50, value2, object3, object4, address, (u8) value5);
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
