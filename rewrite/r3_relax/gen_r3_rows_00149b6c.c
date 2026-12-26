/* GT PSP EBOOT 0x00149b6c - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_00149b6c(u32 value, u32 value2, GenObj_r3_rows_arg2_b293d0 *object3)
{
  void *offset;
  GenObj_r3_rows_arg2_b293d0 *entry;
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  GenObj_r3_rows_arg2_b293d0 *entry2;
  u32 *handle;
  GenObj_r3_rows_00149b6c_ptr4 *entry3;
  s32 offset2;
  s32 offset3;
  s32 offset4;
  offset4 = 0;
  offset3 = 0x7c0;
  offset2 = 0x1e70;
  do
  {
    offset = gen_callee_v_00148f40(value, value2);
    entry3 = (void *)((u8 *) offset + offset2);
    offset = gen_callee_v_00148f98(value, value2);
    entry = (void *)((u8 *) offset + offset3);
    entry->f_0 = entry3->f_0;
    entry2 = ((void *) entry3) + 0xc;
    entry->f_4 = entry3->f_4;
    entry->f_8 = entry3->f_8;
    entry = (void *) (&entry->f_c);
    do
    {
      word = entry2->f_4;
      word2 = entry2->f_8;
      word3 = entry2->f_c;
      entry->f_0 = entry2->f_0;
      entry2 = ((void *) entry2) + 0x10;
      handle = ((void *) entry) + 0x10;
      entry->f_4 = word;
      entry->f_8 = word2;
      entry->f_c = word3;
      entry = (void *) handle;
    }
    while (entry2 != (((void *) entry3) + 0x2c));
    offset4 = offset4 + 1;
    offset2 = offset2 + 0x38;
    *handle = entry2->f_0;
    offset3 = offset3 + 0x30;
  }
  while (offset4 != 4);
  entry = gen_callee_00148f98(value, value2);
  entry2 = ((void *) entry) + 0x990;
  if ((gt_ptr_misalign(entry, 4) | gt_ptr_misalign(object3, 4)) == 0)
  {
    do
    {
      word = entry->f_4;
      word2 = entry->f_8;
      word3 = entry->f_c;
      object3->f_0 = entry->f_0;
      entry = ((void *) entry) + 16;
      object3->f_4 = word;
      object3->f_8 = word2;
      object3->f_c = word3;
      object3 = ((void *) object3) + 16;
    }
    while (entry != entry2);
  }
  else
  {
    do
    {
      word = entry->f_0;
      word2 = entry->f_4;
      word3 = entry->f_8;
      word4 = entry->f_c;
      entry = ((void *) entry) + 16;
      object3->f_0 = word;
      object3->f_4 = word2;
      object3->f_8 = word3;
      object3->f_c = word4;
      object3 = ((void *) object3) + 16;
    }
    while (entry != entry2);
  }
  return;
}
