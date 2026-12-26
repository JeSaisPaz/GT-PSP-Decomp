/* GT PSP EBOOT 0x00249db8 - leaf helper */
#include "r4u_io.h"

u32 r4u_io_00249db8(R4uObj_00249db8_value *value, u32 value2)
{
  R4uFrame_00249db8 frame;
  s32 *handle;
  u32 word;
  u32 word2;
  u32 word3;
  R4uObj_00249db8_ptr2 *entry;
  R4uObj_00249db8_ptr3 *entry2;
  u32 *handle2;
  if (value->f_a4 != 0)
  {
    r4u_callee2_00249d4c(value);
  }
  r4u_callee2_0030c204(frame.f_50, value2, 1);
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
  if (frame.f_90[8] != 0)
  {
    r4u_callee_00249d6c(frame.f_90[8]);
    value->f_a4 = frame.f_90[8];
  }
  return 0;
}
