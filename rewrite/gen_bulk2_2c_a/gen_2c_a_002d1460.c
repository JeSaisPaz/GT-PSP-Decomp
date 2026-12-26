/* GT PSP EBOOT 0x002d1460 - leaf helper */
#include "gen_bulk2_2c_a.h"

u32 gen_2c_a_002d1460(GenObj_2c_a_arg0_9b8a3e *value, u32 value2)
{
  GenFrame_002d1460 frame;
  s32 *handle;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_2c_a_002d1460_ptr2 *entry;
  GenObj_2c_a_002d1460_ptr3 *entry2;
  u32 *handle2;
  gen_callee_002d1394(value);
  gen_callee2_0030c204(frame.f_50, value2, 1);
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
    handle = (void *) (&entry->f_10);
  }
  while (handle2 != (frame.f_50 + 0xc));
  word = *handle2;
  word2 = entry2->f_14;
  entry->f_18 = entry2->f_18;
  entry->f_10 = word;
  entry->f_14 = word2;
  if (frame.f_90[0] == 0)
  {
    value->f_c = 1;
    value->f_8 = frame.f_90[4];
    value->f_4 = frame.f_90[8];
  }
  return (u8) (frame.f_90[0] == 0);
}
