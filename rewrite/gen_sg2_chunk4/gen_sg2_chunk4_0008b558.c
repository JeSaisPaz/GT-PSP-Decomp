/* GT PSP EBOOT 0x0008b558 - leaf helper */
#include "gen_sg2_chunk4.h"
#include "../include/gt_div.h"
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

void gen_sg2_chunk4_0008b558(GenObj_sg2_chunk4_arg0_b8f2f9 *object, s32 value2, u32 value3, u32 value4, void *value5, void *value6, u32 value7, u32 value8, u32 value9_word)
{
  u8 value9 = (u8) value9_word;
  GenFrame_0008b558 frame;
  void *cursor;
  void *handle;
  u32 offset;
  void *cursor2;
  u32 offset2;
  u32 offset3;
  u32 offset4;
  u32 offset5;
  u32 offset6;
  u32 result;
  u32 result2;
  u32 result3;
  s32 offset7;
  u32 word;
  void *handle2;
  u32 *cursor3;
  GenObj_sg2_chunk4_0008b558_ptr2 *entry;
  GenObj_sg2_chunk4_0008b558_ptr3 *entry2;
  s32 offset8;
  void *handle3;
  void *cursor4;
  void *handle4;
  void *handle5;
  void *handle6;
  void *handle7;
  void *handle8;
  void *cursor5;
  void *cursor6;
  GenObj_sg2_chunk4_0008b558_ptr4 *entry3;
  GenObj_sg2_chunk4_0008b558_ptr5 *entry4;
  u64 result4;
  u32 result5;
  u32 result6;
  u32 word2;
  void *handle9;
  void *handle10;
  s8 *handle11;
  u32 result7;
  void *handle12;
  u32 *handle13;
  void *handle14;
  void *handle15;
  frame.f_60 = gen_callee_4bd043_000d6160(value2);
  handle14 = gen_callee_507733_000d6aa4(value2);
  if ((-1) < ((s32) value8))
  {
    frame.f_60 = 1;
  }
  handle = gen_callee_30044b_000d0800();
  offset = gen_callee_7a0cb8_0008b390();
  cursor2 = gen_callee_920981_00090020();
  offset2 = gen_callee_46c8f2_0008fdbc(value6);
  offset3 = gen_callee_624a2f_0009d978();
  offset4 = gen_callee_97c4b2_000a2c78();
  offset5 = gen_callee_cf9b5a_0009d954();
  offset6 = gen_callee_82ff9b_000cc6a4();
  result = gen_callee_96108b_00094874(frame.f_60);
  result2 = gen_callee_575e13_000935c8();
  result3 = gen_callee_3696bf_00094230();
  offset7 = gen_callee_e9fdb3_0008b3e8(object, value2, value6, value7);
  entry4 = GT_LOAD_P(GenObj_sg2_chunk4_0008b558_ptr5, object->f_0);
  entry4->f_0 = 0x594c5052;
  entry4->f_8 = 0x64000000;
  entry4->f_4 = 0;
  cursor6 = (void *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle14) + ((value7 + frame.f_60) * 2)))) * 0x10);
  word = object->f_4;
  cursor5 = cursor6 + 0x198;
  entry4->f_c = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
  result5 = gen_callee_4715a0_0009f64c();
  entry4->f_10 = (((result5 << 0x18) | (((result5 >> 8) & 0xff) << 0x10)) | (((result5 >> 0x10) & 0xff) << 8)) | (result5 >> 0x18);
  result6 = gen_callee_a54012_00132408();
  entry4->f_14 = (((result6 << 0x18) | (((result6 >> 8) & 0xff) << 0x10)) | (((result6 >> 0x10) & 0xff) << 8)) | (result6 >> 0x18);
  entry4->f_18 = 0;
  entry4->f_1c = 0;
  handle11 = gen_callee_a0a056_00132410();
  gen_callee_aa5a2e_00378830(((void *) entry4) + 0x20, handle11, 0x40);
  word2 = object->f_4;
  entry4->f_60 = (((word2 << 0x18) | (((word2 >> 8) & 0xff) << 0x10)) | (((word2 >> 0x10) & 0xff) << 8)) | (word2 >> 0x18);
  cursor3 = ((void *) entry4) + 0x88;
  entry4->f_68 = ((u32) value9) << 0x18;
  entry2 = ((void *) entry4) + 0x70;
  offset8 = 0;
  entry4->f_64 = 0;
  entry4->f_6c = 0;
  do
  {
    offset8 = offset8 + 1;
    entry2->f_0 = 0xffff;
    entry2 = (GenObj_sg2_chunk4_0008b558_ptr3 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) entry2) + 2);
    cursor3[-4] = 0;
    *cursor3 = 0;
    cursor3 = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor3) + 4);
  }
  while (offset8 != 4);
  cursor4 = (void *)(__INTPTR_TYPE__) ((((u32)(__INTPTR_TYPE__) cursor2) + ((u32)(__INTPTR_TYPE__) handle)) + offset);
  offset8 = frame.f_60 * ((offset6 + offset4) + offset5);
  handle9 = (void *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle14) + (frame.f_60 * 2)))) * 0x10) + 0x178);
  GT_STORE_P(entry4->f_ec , (void *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) handle9) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) handle9) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle9) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle9) >> 0x18)));
  handle5 = offset2 + cursor4;
  handle7 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle) + ((u32)(__INTPTR_TYPE__) cursor5));
  handle10 = (void *)(__INTPTR_TYPE__) ((((u32)(__INTPTR_TYPE__) (cursor5 + offset3)) + ((u32)(__INTPTR_TYPE__) handle5)) + offset8);
  handle8 = cursor6 + 0x178;
  handle3 = (void *)(__INTPTR_TYPE__) ((((u32)(__INTPTR_TYPE__) cursor5) + ((u32)(__INTPTR_TYPE__) handle)) + offset);
  handle4 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor5) + ((u32)(__INTPTR_TYPE__) cursor4));
  handle6 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor5) + ((u32)(__INTPTR_TYPE__) handle5));
  GT_STORE_P(entry4->f_98 , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18)));
  GT_STORE_P(frame.f_88 , ((void *) entry4) + 0x178);
  entry4->f_9c = (((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18);
  GT_STORE_P(entry4->f_a4 , (void *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) handle7) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) handle7) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle7) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle7) >> 0x18)));
  GT_STORE_P(entry4->f_a8 , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) cursor2) << 0x18) | (((((u32)(__INTPTR_TYPE__) cursor2) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) cursor2) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) cursor2) >> 0x18)));
  GT_STORE_P(entry4->f_a0 , (void *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) cursor5) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) cursor5) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) cursor5) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) cursor5) >> 0x18)));
  entry4->f_b0 = (((offset2 << 0x18) | (((offset2 >> 8) & 0xff) << 0x10)) | (((offset2 >> 0x10) & 0xff) << 8)) | (offset2 >> 0x18);
  GT_STORE_P(entry4->f_bc , (void *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) handle6) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) handle6) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle6) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle6) >> 0x18)));
  GT_STORE_P(entry4->f_ac , (void *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) handle3) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) handle3) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle3) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle3) >> 0x18)));
  GT_STORE_P(entry4->f_b4 , (void *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) handle4) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) handle4) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle4) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle4) >> 0x18)));
  entry4->f_b8 = (((offset3 << 0x18) | (((offset3 >> 8) & 0xff) << 0x10)) | (((offset3 >> 0x10) & 0xff) << 8)) | (offset3 >> 0x18);
  entry4->f_c0 = (((offset4 << 0x18) | (((offset4 >> 8) & 0xff) << 0x10)) | (((offset4 >> 0x10) & 0xff) << 8)) | (offset4 >> 0x18);
  entry4->f_c4 = (((offset5 << 0x18) | (((offset5 >> 8) & 0xff) << 0x10)) | (((offset5 >> 0x10) & 0xff) << 8)) | (offset5 >> 0x18);
  entry4->f_c8 = (((result << 0x18) | (((result >> 8) & 0xff) << 0x10)) | (((result >> 0x10) & 0xff) << 8)) | (result >> 0x18);
  GT_STORE_P(entry4->f_cc , (void *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) handle10) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) handle10) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle10) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle10) >> 0x18)));
  entry4->f_d4 = (((result3 << 0x18) | (((result3 >> 8) & 0xff) << 0x10)) | (((result3 >> 0x10) & 0xff) << 8)) | (result3 >> 0x18);
  entry4->f_dc = 0x78010000;
  entry4->f_e0 = 0;
  entry4->f_e4 = (((offset6 << 0x18) | (((offset6 >> 8) & 0xff) << 0x10)) | (((offset6 >> 0x10) & 0xff) << 8)) | (offset6 >> 0x18);
  entry4->f_f0 = 0x2000000;
  GT_STORE_P(entry4->f_f4 , (void *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) handle8) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) handle8) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle8) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle8) >> 0x18)));
  entry4->f_d0 = (((result2 << 0x18) | (((result2 >> 8) & 0xff) << 0x10)) | (((result2 >> 0x10) & 0xff) << 8)) | (result2 >> 0x18);
  entry4->f_e8 = (((value7 << 0x18) | (((value7 >> 8) & 0xff) << 0x10)) | (((value7 >> 0x10) & 0xff) << 8)) | (value7 >> 0x18);
  entry4->f_d8 = (((frame.f_60 << 0x18) | (((frame.f_60 >> 8) & 0xff) << 0x10)) | (((frame.f_60 >> 0x10) & 0xff) << 8)) | (frame.f_60 >> 0x18);
  result4 = gen_callee_9ce8fe_0030a9b0(gen_arru8_0049c790);
  cursor2 = (void *)(__INTPTR_TYPE__) ((u32) (((u64) result4) >> 0x20));
  handle = (void *)(__INTPTR_TYPE__) ((u32) result4);
  GT_STORE_P(entry4->f_f8 , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) cursor2) << 0x18) | (((((u32)(__INTPTR_TYPE__) cursor2) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) cursor2) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) cursor2) >> 0x18)));
  GT_STORE_P(entry4->f_fc , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle) << 0x18) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18)));
  gen_callee_65709b_00332018(((void *) entry4) + 0x100, 0, 0x78);
  entry3 = (GenObj_sg2_chunk4_0008b558_ptr4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_88)) + ((frame.f_60 * 8) * 4));
      GT_STORE_P(frame.f_8c , gt_ptr_from_u32(gt_u32_from_ptr((void *) entry3) + (u32) ((((s32)(__INTPTR_TYPE__) handle14) * 4) * 4)));
  GT_STORE_P(frame.f_90 , (GenObj_sg2_chunk4_GenObjNest_0008b558_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_8c)) + ((value7 * 8) * 4)));
  handle14 = gen_callee_2c88f4_000d13fc(value2 + 4, (GenObj_sg2_chunk4_GenObjNest_0008b558_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_90)) + 32));
  result7 = gen_callee_143ac4_000d5ffc(value2, handle14);
  gen_callee_599139_000d6064(value2, result7);
  handle12 = gen_callee_5f166e_000901a0(value5, (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle14) + offset));
  handle13 = gen_callee_3a3753_0008fdd0(value6, handle12);
  GT_STORE_P(frame.f_94 , (void *) gen_callee_1223c9_0009d980(value3, handle13));
  handle14 = gen_callee_5841f5_fix18d13a_00094d30(value4, offset8 + GT_LOAD_P(void, frame.f_94), frame.f_60);
  cursor = handle14;
  if (((s32) value8) < 0)
  {
    frame.f_98 = 0;
    frame.f_3c = 4;
    value8 = frame.f_98;
  }
  else
  {
    if (((s32) (value8 + 1)) <= ((s32) value8))
      goto label_1;
    frame.f_3c = (value8 + 1) - value8;
    frame.f_98 = value8;
  }
  do
  {
    offset8 = gen_callee_ac638f_000d8d90(value2, value8);
    if (offset8 != 0)
    {
      GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_88)->f_0 = (((value8 << 0x18) | (((value8 >> 8) & 0xff) << 0x10)) | (((value8 >> 0x10) & 0xff) << 8)) | (value8 >> 0x18);
      handle = (void *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) GT_LOAD_P(void, frame.f_94)) - ((s32)(__INTPTR_TYPE__) entry4));
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_88))[1] = (u32)(__INTPTR_TYPE__) ((GenObj_sg2_chunk4_GenObjNest_0008b558_1 *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) handle) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18)));
      offset8 = gen_callee_12850d_000a2f74(offset8 + 8, GT_LOAD_P(void, frame.f_94));
      handle = (void *)(__INTPTR_TYPE__) (offset8 - ((s32)(__INTPTR_TYPE__) entry4));
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_88))[2] = (u32)(__INTPTR_TYPE__) ((GenObj_sg2_chunk4_GenObjNest_0008b558_1 *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) handle) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18)));
      offset = 0;
      cursor6 = 0;
      offset8 = gen_callee_0d4689_0009e20c(value3, value8, offset8);
      handle = (void *)(__INTPTR_TYPE__) (offset8 - ((s32)(__INTPTR_TYPE__) entry4));
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_88))[3] = (u32)(__INTPTR_TYPE__) ((GenObj_sg2_chunk4_GenObjNest_0008b558_1 *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) handle) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18)));
      GT_STORE_P(frame.f_94 , (void *) gen_callee_f11033_000db1f4(value2, value8, offset8));
      handle = (void *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) entry3) - ((s32)(__INTPTR_TYPE__) entry4));
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_88))[5] = (u32)(__INTPTR_TYPE__) ((GenObj_sg2_chunk4_GenObjNest_0008b558_1 *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) handle) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18)));
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_88))[6] = 0;
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_88))[7] = 0;
      do
      {
        entry = gen_callee_6b5439_000944cc(value4, value8, cursor6);
        handle = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor) - ((s32)(__INTPTR_TYPE__) entry4));
        cursor6 = cursor6 + 1;
        if (((u32)(__INTPTR_TYPE__) entry) != 0)
        {
          GT_STORE_P(entry3->f_0 , (void *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) handle) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18)));
          cursor = gen_callee_91c5f5_000935d0((GenObj_sg2_chunk4_0008b558_ptr2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + 32), cursor);
          handle = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor) - ((s32)(__INTPTR_TYPE__) entry4));
          GT_STORE_P(entry3->f_4 , (void *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) handle) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) handle) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle) >> 0x18)));
          offset = offset + 1;
          entry3->f_c = 0;
          entry3->f_8 = 0;
          entry3 = (GenObj_sg2_chunk4_0008b558_ptr4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry3) + 16);
          cursor = (void *) GT_LOAD_FN(GenVfn_0008b558_1, GT_LOAD_P(GenVt_0008b558_ptr2, entry->f_0)->f_6c)(entry, value8, cursor);
        }
      }
      while (cursor6 != ((void *) 2));
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_88))[4] = (u32)(__INTPTR_TYPE__) ((GenObj_sg2_chunk4_GenObjNest_0008b558_1 *)(__INTPTR_TYPE__) ((((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18)));
      GT_STORE_P(frame.f_88 , (GenObj_sg2_chunk4_GenObjNest_0008b558_1 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_88)) + 32));
    }
    value8 = value8 + 1;
  }
  while ((frame.f_3c + frame.f_98) != value8);
  label_1:
  offset = gt_sdiv((s32) (object->f_4 - offset7), (s32) ((value7 * 8) + 4));

  handle = (void *)(__INTPTR_TYPE__) (offset & 0xfffffff0);
  if (0 < ((s32) value7))
  {
    cursor2 = 0;
    do
    {
      handle15 = (void *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) cursor) - ((s32)(__INTPTR_TYPE__) entry4));
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_8c))[2] = (u32)(__INTPTR_TYPE__) ((GenObj_sg2_chunk4_GenObjNest_0008b558_1 *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) handle15) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) handle15) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle15) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle15) >> 0x18)));
      cursor2 = cursor2 + 1;
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_8c))[3] = 0;
      GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_8c)->f_0 = (((((u32)(__INTPTR_TYPE__) handle) << 0x1b) | ((((offset & 0x1ffffff0) >> 5) & 0xff) << 0x10)) | ((((offset & 0x1ffffff0) >> 0xd) & 0xff) << 8)) | ((offset & 0x1ffffff0) >> 0x15);
      ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_8c))[1] = 0;
      cursor = (((s32)(__INTPTR_TYPE__) handle) * 8) + cursor;
      GT_STORE_P(frame.f_8c , ((GenObj_sg2_chunk4_GenObjNest_0008b558_1 *) ((void *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_8c) + 32)));
    }
    while (value7 != ((u32)(__INTPTR_TYPE__) cursor2));
  }
  offset7 = 2;
  do
  {
    cursor2 = (void *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) cursor) - ((s32)(__INTPTR_TYPE__) entry4));
    ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_90))[2] = (u32)(__INTPTR_TYPE__) ((GenObj_sg2_chunk4_GenObjNest_0008b558_1 *)(__INTPTR_TYPE__) ((((((s32)(__INTPTR_TYPE__) cursor2) * 0x1000000) | (((((u32)(__INTPTR_TYPE__) cursor2) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) cursor2) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) cursor2) >> 0x18)));
    offset7 = offset7 + (-1);
    cursor = (((s32)(__INTPTR_TYPE__) handle) * 2) + cursor;
    GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_90)->f_0 = (((((u32)(__INTPTR_TYPE__) handle) << 0x19) | ((((offset & 0x7ffffff0) >> 7) & 0xff) << 0x10)) | ((((offset & 0x7ffffff0) >> 0xf) & 0xff) << 8)) | ((offset & 0x7ffffff0) >> 0x17);
    ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_90))[1] = 0;
    ((u32 *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_90))[3] = 0;
    GT_STORE_P(frame.f_90 , ((GenObj_sg2_chunk4_GenObjNest_0008b558_1 *) ((void *) GT_LOAD_P(GenObj_sg2_chunk4_GenObjNest_0008b558_1, frame.f_90) + 16)));
  }
  while (offset7 != 0);
  return;
}
