/* GT PSP EBOOT 0x000c7c70 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000c7c70_op(s32 value, s32 value2)
{
  u8 word;
  s32 offset;
  s32 offset2;
  GenObj_rem_000c7c70_ptr *entry;
  u32 *entry2;
  GenObj_rem_000c7c70_ptr3 *entry3;
  GenObj_rem_000c7c70_ptr4 *entry4;
  u8 *handle;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      handle = gen_arru8_004e2e10;
      entry4 = (void *) gen_arru8_004e2e38;
      do
      {
        gen_callee_43eac0_00324dcc(handle);
        entry4->f_0 = 0;
        entry4->f_4 = 0xffffffff;
        entry4->f_8 = 0xffffffff;
        offset = 0x22;
        do
        {
          word = offset != (-1);
          offset = offset + (-1);
        }
        while (word);
        entry4->f_5d8 = 2;
        entry4->f_5dc = 0x3ecccccd;
        entry4->f_5cc = 0;
        entry4->f_5d4 = 0;
        offset = 0x24;
        entry4->f_5c8 = 0;
        entry4->f_5d0 = 0;
        entry4->f_5e0 = 0x40800000;
        entry4->f_5e4 = 0;
        entry4->f_5e8 = 0;
        entry4->f_60c = 0;
        entry4->f_60d = 0;
        entry4->f_610 = 0;
        entry4->f_614 = 0;
        do
        {
          offset2 = 1;
          do
          {
            word = offset2 != 0;
            offset2 = offset2 + (-1);
          }
          while (word);
          offset = offset + (-1);
        }
        while (offset != 0);
        offset = 0;
        entry = ((GenObj_rem_000c7c70_ptr *)(void *)(((u8 *)(handle)) + (0x30)));
        entry3 = (void *) handle;
        do
        {
          offset = offset + 1;
          entry->f_8 = 0;
          entry->f_c = 0;
          entry->f_10 = 0;
          entry->f_14 = 0;
          entry->f_18 = 0;
          entry->f_1c = 0;
          entry = ((void *) entry) + 0x28;
          entry3->f_50 = 0;
          entry3->f_54 = 0;
          entry3->f_58 = 0;
          entry3 = ((void *) entry3) + 0x28;
        }
        while (offset != 0x24);
        offset = 0;
        entry2 = (u32 *) (void *) (handle + 0x64c);
        entry3 = (void *) handle;
        do
        {
          offset = offset + 1;
          entry2[-3] = 0;
          entry2[-2] = 0;
          entry2[-1] = 0;
          entry2[0] = 0;
          entry2[1] = 0;
          entry2[2] = 0;
          entry2 = (u32 *) (void *) (((u8 *) entry2) + 0x24);
          entry3->f_65c = 0x3f800000;
          entry3->f_660 = 0;
          entry3->f_658 = 0;
          entry3 = ((void *) entry3) + 0x24;
        }
        while (offset != 0x24);
        handle = (((u8 *)(handle)) + (0xb60));
        entry4 = ((void *) entry4) + 0xb60;
      }
      while (handle != gen_arru8_004e5b90);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    handle = gen_arru8_004e5030;
    do
    {
      gen_callee_f24f80_000c7bc8(handle);
      gen_callee_ad8094_00324dc4(handle);
      word = handle != gen_arru8_004e2e10;
      handle = (((u8 *)(handle)) + ((-0xb60)));
    }
    while (word);
  }
  return;
}
