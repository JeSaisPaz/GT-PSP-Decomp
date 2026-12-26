/* GT PSP EBOOT 0x0024bf28 - leaf helper */
#include "r4u_props.h"

R4uObj_0024bf28_ptr2 *r4u_props_0024bf28(u32 value, u32 value2, u32 *object3)
{
  R4uFrame_0024bf28 frame;
  s32 *handle;
  u32 word;
  u32 word2;
  R4uObj_0024bf28_ptr2 *entry;
  u32 word3;
  R4uObj_0024bf28_ptr3 *entry2;
  R4uObj_0024bf28_ptr4 *entry3;
  (void) value;
  r4u_callee_0030c204(frame.f_50, value2, 1);
  handle = frame.f_90;
  entry = (void *) frame.f_50;
  do
  {
    entry3 = (void *) entry;
    entry2 = (void *) handle;
    word = entry3->f_4;
    word2 = entry3->f_8;
    word3 = entry3->f_c;
    entry2->f_0 = entry3->f_0;
    entry = ((void *) entry3) + 0x10;
    entry2->f_4 = word;
    entry2->f_8 = word2;
    entry2->f_c = word3;
    handle = (void *) (&entry2->f_10);
  }
  while (((void *) entry) != (frame.f_50 + 0xc));
  word = entry->f_0;
  word2 = entry3->f_14;
  entry2->f_18 = entry3->f_18;
  entry2->f_10 = word;
  entry2->f_14 = word2;
  if (frame.f_90[0] == 0)
  {
    entry = r4u_callee_0035e344(0xc);
    entry->f_0 = 0;
    entry->f_8 = 0;
    entry->f_4 = 0;
    entry->f_0 = frame.f_90[8];
    entry->f_8 = frame.f_90[4];
    *object3 = 0;
  }
  else
  {
    entry = 0;
    *object3 = 0x80460005;
  }
  return entry;
}
