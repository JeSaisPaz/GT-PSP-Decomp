/* GT PSP EBOOT 0x0013cbf8 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0013cbf8(GenObj_r3_rows_arg0_ba0789 *value)
{
  s8 *handle;
  s8 offset;
  GenObj_r3_rows_0013cbf8_tmp *entry;
  GenObj_r3_rows_0013cbf8_ptr2 *entry2;
  GenObj_r3_rows_0013cbf8_ptr3 *entry3;
  void *cursor;
  s32 offset2;
  GenObj_r3_rows_0013cbf8_tmp4 *entry4;
  GenObj_r3_rows_0013cbf8_tmp5 *entry5;
  GenObj_r3_rows_0013cbf8_tmp6 *entry6;
  void *handle2;
  void *handle3;
  entry5 = 0;
  entry4 = GT_LOAD_P(GenObj_r3_rows_0013cbf8_tmp4, value->f_8);
  entry6 = GT_LOAD_P(GenObj_r3_rows_0013cbf8_tmp6, value->f_c);
  do
  {
    entry = gen_callee3_00151300(value, entry5);
    entry5 = ((void *) entry5) + 1;
    entry->f_7c = 0;
    entry->f_28 = 0;
    entry->f_70 = 0;
    entry->f_78 = 0;
    entry->f_74 = 0;
    entry->f_88 = 0;
    entry->f_8c = 0;
    entry->f_30 = 0;
    entry->f_2c = 0;
    entry->f_34 = 0;
    entry->f_53 = 0;
    entry->f_38 = 0x3f800000;
  }
  while (entry5 != ((void *) 4));
  offset2 = 0;
  entry5 = (void *) entry4;
  entry = (void *) entry4;
  cursor = entry6;
  do
  {
    entry->f_60c = 0;
    offset2 = offset2 + 1;
    handle = cursor + 0x284;
    cursor = cursor + 1;
    if (((u8) ((*handle) - 3U)) < 2)
    {
      entry->f_60c = 1;
    }
    entry5->f_5fc = 0;
    entry = ((void *) entry) + 1;
    entry5 = ((void *) entry5) + 4;
  }
  while (offset2 != 2);
  entry4->f_5fa = 0;
  offset = entry6->f_270;
  if ((((((u8) (offset - 4U)) < 3) || (offset == '\n')) || (offset == '\t')) || (offset == '\v'))
  {
    entry4->f_5fa = 1;
  }
  entry4->f_4f0 = 0x3f800000;
  entry5 = 0;
  entry4->f_5f4 = 0;
  entry4->f_6f8 = 0;
  entry4->f_6f0 = 0;
  entry4->f_6f4 = 0;
  entry4->f_6e4 = 0;
  entry4->f_6e8 = 0;
  entry4->f_6ec = 0;
  entry4->f_51c = 0;
  entry4->f_520 = 0;
  entry4->f_528 = gt_fpu_neg(entry6->f_78);
  handle2 = (void *) GT_LOAD_P(void, entry6->f_78_ptr);
  entry4->f_524 = 0;
  GT_STORE_P(entry4->f_52c , handle2);
  gen_callee_001548bc(value);
  gen_callee_00157abc(value);
  entry4->f_732 = 0xff;
  entry4->f_760 = 0;
  entry4->f_75c = 0;
  entry4->f_758 = 0;
  entry4->f_750 = 0;
  entry4->f_754 = 0;
  entry4->f_74f = 0;
  entry4->f_733 = 0;
  entry4->f_6b0 = 0;
  entry4->f_67c = 0;
  entry4->f_680 = 0;
  entry4->f_6cc = 0;
  entry4->f_6d0 = 0;
  entry4->f_6d4 = 0;
  entry4->f_518 = 0;
  entry4->f_508 = 0;
  entry4->f_530 = 0;
  entry4->f_534 = 0;
  entry4->f_5e0 = 0;
  entry4->f_538 = 0;
  entry4->f_53c = 0;
  do
  {
    entry6 = gen_callee3_00151300(value, entry5);
    entry5 = ((void *) entry5) + 1;
    entry6->f_84 = 0;
  }
  while (entry5 != ((void *) 4));
  entry4->f_50a = 0;
  entry5 = 0;
  entry4->f_5a4 = 0;
  entry4->f_59c = 0;
  entry4->f_584 = 0;
  entry4->f_5a0 = 0;
  entry4->f_57c = 0;
  entry4->f_580 = 0;
  entry4->f_5a8 = 0;
  entry4->f_5ac = 0;
  entry4->f_5b0 = 0;
  entry4->f_58a = 0;
  entry4->f_588 = 0;
  entry4->f_58c = 0;
  entry4->f_57b = 0;
  entry4->f_579 = 0;
  gen_callee2_0013c20c(value, 0.0f);
  gen_callee_00159cac(value, 1);
  entry4->f_58e = 0;
  entry4->f_730 = 0;
  entry4->f_731 = 0;
  entry4->f_744 = 0;
  entry4->f_740 = 0;
  entry4->f_748 = 0;
  entry4->f_749 = 0;
  entry4->f_74a = 0;
  entry4->f_738 = 0;
  entry4->f_73c = 0;
  handle3 = gen_callee_00145af4(value);
  gen_callee_00145ac4(handle3);
  entry4->f_735 = 0x7f;
  entry4->f_500 = 0;
  entry4->f_502 = 0;
  entry4->f_504 = 0;
  entry4->f_506 = 0;
  entry4->f_734 = 0x7f;
  entry4->f_736 = 0;
  do
  {
    entry6 = gen_callee3_00151300(value, entry5);
    entry5 = ((void *) entry5) + 1;
    entry6->f_108 = 0;
    entry6->f_20 = 0;
    entry6->f_4c = 0;
    entry6->f_24 = 0;
    entry6->f_3c = 0;
    entry6->f_68 = 0;
    entry6->f_c4 = 0;
    entry6->f_d4 = 0;
    entry6->f_dc = 0;
    entry6->f_e0 = 0;
    entry6->f_f8 = 0;
    entry6->f_fc = 0;
    entry6->f_6c = 0;
    entry6->f_f0 = 0;
    entry6->f_f4 = 0;
    entry6->f_80 = 0;
    entry6->f_44 = 0;
    entry6->f_48 = 0;
    entry6->f_40 = 0;
    entry6->f_c0 = 0;
    entry6->f_100 = 0;
    entry6->f_104 = 0;
  }
  while (entry5 != ((void *) 4));
  entry4->f_512 = 0xc;
  entry5 = 0;
  entry4->f_6d8 = entry4->f_704;
  entry4->f_6c4 = 0;
  entry4->f_6c8 = 0;
  entry4->f_5f9 = 0;
  entry4->f_5ec = 0;
  entry4->f_590 = 0;
  entry4->f_50e = 0;
  entry4->f_50f = 0;
  entry4->f_6dc = 0;
  entry4->f_69c = 0;
  entry4->f_50b = 0;
  entry4->f_50c = 0;
  entry4->f_50d = 0;
  entry4->f_684 = 0;
  entry4->f_688 = 0;
  entry4->f_68c = 0;
  entry4->f_6b4 = 0;
  entry4->f_6b8 = 0;
  entry4->f_6bc = 0;
  entry4->f_6c0 = 0;
  entry4->f_6e0 = 0;
  entry4->f_6a4 = 0;
  entry4->f_6ac = 0;
  do
  {
    entry6 = gen_callee3_00151300(value, entry5);
    entry5 = ((void *) entry5) + 1;
    entry6->f_a0 = 0;
  }
  while (entry5 != ((void *) 4));
  entry4->f_564 = 0x3f800000;
  entry4->f_74c = 0;
  entry4->f_550 = 0;
  entry4->f_558 = 0;
  entry4->f_554 = 0;
  entry4->f_55c = 0;
  entry4->f_560 = 0;
  entry4->f_74e = 0;
  entry4->f_74b = 0;
  entry4->f_698 = 0;
  gen_callee_0015b41c(value);
  entry4 = 0;
  entry3 = GT_LOAD_P(GenObj_r3_rows_0013cbf8_ptr3, value->f_14);
  entry2 = (void *) entry3;
  do
  {
    entry4 = ((void *) entry4) + 1;
    entry2->f_0 = 0;
    entry2 = ((void *) entry2) + 4;
  }
  while (entry4 != ((void *) 2));
  entry4 = 0;
  entry2 = (void *) entry3;
  do
  {
    entry4 = ((void *) entry4) + 1;
    entry2->f_14 = 0;
    entry2 = ((void *) entry2) + 4;
  }
  while (entry4 != ((void *) 3));
  entry3->f_8 = 0x3f800000;
  entry2 = (void *) (((void *) entry3) + 32);
  entry4 = 0;
  entry3->f_c = 0;
  entry3->f_10 = 0;
  do
  {
    entry4 = ((void *) entry4) + 1;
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
  while (entry4 != ((void *) 4));
  return;
}

