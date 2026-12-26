/* GT PSP EBOOT 0x001496d0 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_001496d0(u32 value, u32 value2, GenObj_r3_rows_arg2_b293d0 *object3)
{
  u8 word;
  u8 word2;
  GenObj_r3_rows_001496d0_ptr *entry;
  GenObj_r3_rows_001496d0_ptr2 *entry2;
  void *offset;
  GenObj_r3_rows_001496d0_ptr3 *entry3;
  u32 word3;
  u32 word4;
  u32 word5;
  GenObj_r3_rows_arg2_b293d0 *entry4;
  u32 *handle;
  s32 offset2;
  s32 offset3;
  s32 offset4;
  entry = gen_callee_00148fb8(gt_ptr_from_u32(value), value2);
  entry2 = gen_callee_00148f98(value, value2);
  word = entry->f_2;
  word2 = entry->f_0;
  entry3 = ((void *) object3) + 0x990;
  if ((gt_ptr_misalign(object3, 4) | gt_ptr_misalign(entry2, 4)) == 0)
  {
    do
    {
      word3 = object3->f_4;
      word4 = object3->f_8;
      word5 = object3->f_c;
      entry2->f_0 = object3->f_0;
      object3 = ((void *) object3) + 0x10;
      entry2->f_4 = word3;
      entry2->f_8 = word4;
      entry2->f_c = word5;
      entry2 = (void *) (&entry2->f_10);
    }
    while (((void *) object3) != entry3);
  }
  else
  {
    do
    {
      word3 = object3->f_4;
      word4 = object3->f_8;
      word5 = object3->f_c;
      entry2->f_0 = object3->f_0;
      object3 = ((void *) object3) + 0x10;
      entry2->f_4 = word3;
      entry2->f_8 = word4;
      entry2->f_c = word5;
      entry2 = (void *) (&entry2->f_10);
    }
    while (((void *) object3) != entry3);
  }
  entry->f_770 = 0xffffffff;
  offset4 = 0;
  entry->f_774 = 0xffffffff;
  offset3 = 0x7c0;
  offset2 = 0x1e70;
  entry->f_2 = word;
  entry->f_0 = word2;
  entry->f_690 = 0xffffffff;
  entry->f_694 = 0xffffffff;
  do
  {
    offset = gen_callee_v_00148f40(value, value2);
    entry2 = (void *)((u8 *) offset + offset2);
    offset = gen_callee_v_00148f98(value, value2);
    entry3 = (void *)((u8 *) offset + offset3);
    entry4 = (void *) (&entry3->f_c);
    entry2->f_0 = entry3->f_0;
    entry2->f_4 = entry3->f_4;
    word3 = entry3->f_8;
    entry2->f_30 = 0xffffffff;
    entry2->f_34 = 0xffffffff;
    entry2->f_8 = word3;
    entry2 = ((void *) entry2) + 12;
    do
    {
      word3 = entry4->f_4;
      word4 = entry4->f_8;
      word5 = entry4->f_c;
      entry2->f_0 = entry4->f_0;
      entry4 = ((void *) entry4) + 16;
      handle = ((void *) entry2) + 16;
      entry2->f_4 = word3;
      entry2->f_8 = word4;
      entry2->f_c = word5;
      entry2 = (void *) handle;
    }
    while (entry4 != (((void *) entry3) + 44));
    offset4 = offset4 + 1;
    offset2 = offset2 + 0x38;
    *handle = entry4->f_0;
    offset3 = offset3 + 0x30;
  }
  while (offset4 != 4);
  entry3 = gen_callee_00148fd8(value, value2);
  offset2 = 0;
  entry2 = (void *) entry3;
  do
  {
    offset2 = offset2 + 1;
    entry2->f_0 = 0;
    entry2 = ((void *) entry2) + 4;
  }
  while (offset2 != 2);
  offset2 = 0;
  entry2 = (void *) entry3;
  do
  {
    offset2 = offset2 + 1;
    entry2->f_14 = 0;
    entry2 = ((void *) entry2) + 4;
  }
  while (offset2 != 3);
  entry3->f_8 = 0x3f800000;
  entry2 = ((void *) entry3) + 32;
  offset2 = 0;
  entry3->f_c = 0;
  entry3->f_10 = 0;
  do
  {
    offset2 = offset2 + 1;
    entry2->f_0 = 0;
    entry2->f_4 = 0x3f800000;
    entry2->f_8 = 0;
    entry2->f_c = 0;
    entry2->f_10 = 0x3f800000;
    entry2->f_14 = 0;
    entry2->f_18 = 0;
    entry2->f_1c = 0;
    entry2->f_20 = 0;
    entry2->f_21 = 0;
    entry2 = ((void *) entry2) + 36;
  }
  while (offset2 != 4);
  return;
}
