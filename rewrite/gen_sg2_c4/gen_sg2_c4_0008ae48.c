/* GT PSP EBOOT 0x0008ae48 - leaf helper */
#include "gen_sg2_c4.h"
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

void *gen_sg2_c4_0008ae48(GenObj_sg2_c4_arg0_862ffb *object, u32 value2, u32 value3)
{
  GenFrame_0008ae48 frame;
  u8 word;
  void *cursor;
  void *cursor2;
  void *cursor3;
  void *cursor4;
  void *handle;
  s32 offset;
  GenObj_sg2_c4_0008ae48_ptr *entry;
  void *handle2;
  void *cursor5;
  void *cursor6;
  GenObj_sg2_c4_0008ae48_tmp10 *entry2;
  s32 offset2;
  s32 state;
  void *handle3;
  u32 word2;
  GenObj_sg2_c4_0008ae48_ptr2 *entry3;
  void *cursor7;
  u32 word3;
  u32 word4;
  void *handle4;
  u32 word5;
  void *handle5;
  GenObj_sg2_c4_0008ae48_ptr3 *entry4;
  void *handle6;
  GenObj_sg2_c4_0008ae48_ptr4 *entry5;
  void *handle7;
  void *handle8;
  void *handle9;
  s32 offset3;
  u32 word6;
  u32 word7;
  u32 word8;
  u32 word9;
  GenObj_sg2_c4_0008ae48_ptr5 *entry6;
  GenObj_sg2_c4_0008ae48_ptr6 *entry7;
  u32 missing = 0;
  offset = gen_callee_e668a0_0008bc28(value2, value3);
  handle3 = 0;
  if (offset != 0)
  {
    if (object->f_1d4 != '\0')
    {
      gen_callee_dd00dc_0008aa68(object);
    }
    gen_callee_cf4a8f_0008b3cc(frame.f_50);
    gen_callee_f0731d_0008b53c(frame.f_50, value2, value3);
    object->f_0 = frame.f_4c;
    frame.f_40 = gen_callee_9a421b_0008c068(frame.f_50);
    entry = gen_callee_ac719b_0008b548(frame.f_50);
    entry4 = ((void *) entry) + 0x20;
    object->f_8 = entry->f_0;
    handle2 = (void *) GT_LOAD_P(void, entry->f_4_ptr);
    GT_STORE_P(object->f_c , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle2) & 0xff000000) | (((((u32)(__INTPTR_TYPE__) handle2) >> 0x10) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle2) >> 8) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle2) & 0xff)));
    handle3 = GT_LOAD_P(void, entry->f_18);
    word2 = entry->f_1c;
    word3 = entry->f_c;
    word4 = entry->f_10;
    word5 = entry->f_14;
    object->f_10 = entry->f_8;
    object->f_14 = word3;
    object->f_18 = word4;
    object->f_1c = word5;
    GT_STORE_P(object->f_20_ptr1 , handle3);
    object->f_24 = word2;
    entry5 = ((void *) object) + 0x28;
    do
    {
      handle3 = GT_LOAD_P(void, entry4->f_4);
      word2 = entry4->f_8;
      word3 = entry4->f_c;
      entry5->f_0 = entry4->f_0;
      entry4 = ((void *) entry4) + 0x10;
      GT_STORE_P(entry5->f_4_ptr1 , handle3);
      entry5->f_8 = word2;
      entry5->f_c = word3;
      entry5 = ((void *) entry5) + 0x10;
    }
    while (((void *) entry4) != (&entry->f_60));
    handle8 = (void *) GT_LOAD_P(void, entry->f_78_ptr);
    handle9 = (void *) GT_LOAD_P(void, entry->f_7c_ptr);
    word4 = entry->f_80;
    word5 = entry->f_84;
    word6 = entry->f_88;
    word7 = entry->f_8c;
    word8 = entry->f_90;
    word9 = entry->f_94;
    handle4 = (void *) GT_LOAD_P(void, entry->f_70_ptr);
    handle5 = (void *) GT_LOAD_P(void, entry->f_74_ptr);
    handle3 = GT_LOAD_P(void, entry->f_60);
    word2 = entry->f_68;
    word3 = entry->f_6c;
    handle6 = (void *) GT_LOAD_P(void, entry->f_98_ptr);
    handle7 = (void *) GT_LOAD_P(void, entry->f_9c_ptr);
    object->f_6c = entry->f_64;
    object->f_70 = word2;
    object->f_74 = word3;
    GT_STORE_P(object->f_68_ptr1 , handle3);
    GT_STORE_P(object->f_78_ptr1 , handle4);
    GT_STORE_P(object->f_7c_ptr1 , handle5);
    GT_STORE_P(object->f_80_ptr1 , handle8);
    GT_STORE_P(object->f_84_ptr1 , handle9);
    object->f_88 = word4;
    object->f_8c = word5;
    object->f_90 = word6;
    object->f_94 = word7;
    object->f_98 = word8;
    object->f_9c = word9;
    GT_STORE_P(object->f_a0_ptr1 , handle6);
    GT_STORE_P(object->f_a4_ptr1 , handle7);
    handle2 = (void *) GT_LOAD_P(void, entry->f_a0_ptr);
    GT_STORE_P(object->f_a8 , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle2) & 0xff000000) | (((((u32)(__INTPTR_TYPE__) handle2) >> 0x10) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle2) >> 8) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle2) & 0xff)));
    handle2 = (void *) GT_LOAD_P(void, entry->f_a4_ptr);
    GT_STORE_P(object->f_ac , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle2) & 0xff000000) | (((((u32)(__INTPTR_TYPE__) handle2) >> 0x10) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle2) >> 8) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle2) & 0xff)));
    object->f_b0 = entry->f_a8;
    handle2 = (void *) GT_LOAD_P(void, entry->f_ac_ptr);
    GT_STORE_P(object->f_b4 , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle2) & 0xff000000) | (((((u32)(__INTPTR_TYPE__) handle2) >> 0x10) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle2) >> 8) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle2) & 0xff)));
    object->f_b8 = entry->f_b0;
    handle2 = (void *) GT_LOAD_P(void, entry->f_b4_ptr);
    GT_STORE_P(object->f_bc , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle2) & 0xff000000) | (((((u32)(__INTPTR_TYPE__) handle2) >> 0x10) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle2) >> 8) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle2) & 0xff)));
    object->f_c0 = entry->f_b8;
    handle2 = (void *) GT_LOAD_P(void, entry->f_bc_ptr);
    GT_STORE_P(object->f_c4 , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle2) & 0xff000000) | (((((u32)(__INTPTR_TYPE__) handle2) >> 0x10) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle2) >> 8) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle2) & 0xff)));
    handle3 = GT_LOAD_P(void, entry->f_c4);
    word2 = entry->f_c8;
    object->f_c8 = entry->f_c0;
    object->f_d0 = word2;
    GT_STORE_P(object->f_cc_ptr1 , handle3);
    handle2 = (void *) GT_LOAD_P(void, entry->f_cc_ptr);
    GT_STORE_P(object->f_d4 , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle2) & 0xff000000) | (((((u32)(__INTPTR_TYPE__) handle2) >> 0x10) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle2) >> 8) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle2) & 0xff)));
    handle3 = GT_LOAD_P(void, entry->f_d4);
    word2 = entry->f_d8;
    object->f_d8 = entry->f_d0;
    object->f_e0 = word2;
    GT_STORE_P(object->f_dc_ptr1 , handle3);
    handle2 = (void *) GT_LOAD_P(void, entry->f_dc_ptr);
    GT_STORE_P(object->f_e4 , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle2) & 0xff000000) | (((((u32)(__INTPTR_TYPE__) handle2) >> 0x10) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle2) >> 8) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle2) & 0xff)));
    handle3 = GT_LOAD_P(void, entry->f_e4);
    object->f_e8 = entry->f_e0;
    GT_STORE_P(object->f_ec_ptr1 , handle3);
    object->f_f0 = entry->f_e8;
    handle2 = (void *) GT_LOAD_P(void, entry->f_ec_ptr);
    GT_STORE_P(object->f_f4 , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle2) & 0xff000000) | (((((u32)(__INTPTR_TYPE__) handle2) >> 0x10) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle2) >> 8) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle2) & 0xff)));
    object->f_f8 = entry->f_f0;
    handle2 = (void *) GT_LOAD_P(void, entry->f_f4_ptr);
    GT_STORE_P(object->f_fc , (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) handle2) & 0xff000000) | (((((u32)(__INTPTR_TYPE__) handle2) >> 0x10) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) handle2) >> 8) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) handle2) & 0xff)));
    handle3 = GT_LOAD_P(void, entry->f_fc);
    object->f_100 = entry->f_f8;
    GT_STORE_P(object->f_104_ptr1 , handle3);
    entry5 = ((void *) entry) + 0x100;
    entry4 = (GenObj_sg2_c4_0008ae48_ptr3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) object) + 264);
    do
    {
      entry7 = (void *) entry4;
      entry6 = (void *) entry5;
      handle3 = GT_LOAD_P(void, entry6->f_4);
      word2 = entry6->f_8;
      handle2 = (void *) GT_LOAD_P(void, entry6->f_c_ptr);
      entry7->f_0 = entry6->f_0;
      entry5 = (GenObj_sg2_c4_0008ae48_ptr4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry6) + 16);
      GT_STORE_P(entry7->f_4_ptr1 , handle3);
      entry7->f_8 = word2;
      GT_STORE_P(entry7->f_c_ptr1 , handle2);
      entry4 = (GenObj_sg2_c4_0008ae48_ptr3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry7) + 16);
    }
    while (((void *) entry5) != ((GenObj_sg2_c4_0008ae48_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + 368)));
    handle3 = (void *) GT_LOAD_P(void, entry5->f_0_ptr);
    entry7->f_14 = entry6->f_14;
    GT_STORE_P(entry7->f_10_ptr1 , handle3);
    cursor5 = (void *) GT_LOAD_P(void, object->f_f0_ptr);
    cursor5 = (void *)(__INTPTR_TYPE__) ((((((u32)(__INTPTR_TYPE__) cursor5) << 0x18) | (((((u32)(__INTPTR_TYPE__) cursor5) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) cursor5) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) cursor5) >> 0x18));
    GT_STORE_P(object->f_180_ptr2 , cursor5);
    if (((s32)(__INTPTR_TYPE__) cursor5) < 1)
    {
      object->f_184 = 0;
    }
    else
    {
      handle3 = gen_callee_7e7948_0036061c(((u32)(__INTPTR_TYPE__) cursor5) << 5);
      if (cursor5 != 0)
      {
        cursor6 = (void *) 1;
        do
        {
          word = cursor5 != cursor6;
          cursor6 = cursor6 + 1;
        }
        while (word);
      }
      GT_STORE_P(object->f_184_ptr2 , (void *) handle3);
      if (0 < ((s32) object->f_180))
      {
        offset3 = 0;
        offset = 0;
        do
        {
          cursor5 = GT_LOAD_P(void, object->f_f4);
          offset3 = offset3 + 1;
          entry2 = (GenObj_sg2_c4_0008ae48_tmp10 *)(__INTPTR_TYPE__) (offset + ((((((u32)(__INTPTR_TYPE__) cursor5) << 0x18) | (((((u32)(__INTPTR_TYPE__) cursor5) >> 8) & 0xff) << 0x10)) | (((((u32)(__INTPTR_TYPE__) cursor5) >> 0x10) & 0xff) << 8)) | (((u32)(__INTPTR_TYPE__) cursor5) >> 0x18)));
          cursor5 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c4_0008ae48_tmp10 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 3))) & 3);
          cursor6 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c4_0008ae48_tmp10 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 7))) & 3);
          cursor7 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c4_0008ae48_tmp10 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 0xb))) & 3);
          cursor = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c4_0008ae48_tmp10 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 0xf))) & 3);
          cursor2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c4_0008ae48_tmp10 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 0x13))) & 3);
          cursor3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c4_0008ae48_tmp10 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 0x17))) & 3);
          cursor4 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c4_0008ae48_tmp10 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 0x1b))) & 3);
          handle = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c4_0008ae48_tmp10 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 4))) & 3);
          handle4 = (void *)(__INTPTR_TYPE__) (((((*((s32 *) (((u8 *) (((u8 *) entry2) + 7)) - ((u8 *) cursor6)))) << (((s32) (3 - ((s32)(__INTPTR_TYPE__) cursor6))) * 8)) | (((u32)(__INTPTR_TYPE__) handle4) & (((u32) (0xffffffffull >> (((s32)(__INTPTR_TYPE__) (cursor6 + 1)) * 8)))))) & (((u32) (0xffffffffull << (((s32) (4 - ((s32)(__INTPTR_TYPE__) handle))) * 8))))) | ((*((u32 *) (((u8 *) (((u8 *) entry2) + 4)) - ((u8 *) handle)))) >> (((s32)(__INTPTR_TYPE__) handle) * 8)));
          cursor6 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) entry2) + 8)) & 3);
          handle5 = (void *)(__INTPTR_TYPE__) (((((*((s32 *) (((u8 *) (((void *) entry2) + 0xb)) - ((u8 *) cursor7)))) << (((s32) (3 - ((s32)(__INTPTR_TYPE__) cursor7))) * 8)) | (((u32)(__INTPTR_TYPE__) handle5) & (((u32) (0xffffffffull >> (((s32)(__INTPTR_TYPE__) (cursor7 + 1)) * 8)))))) & (((u32) (0xffffffffull << (((s32) (4 - ((s32)(__INTPTR_TYPE__) cursor6))) * 8))))) | ((*((u32 *) (((u8 *) (((void *) entry2) + 8)) - ((u8 *) cursor6)))) >> (((s32)(__INTPTR_TYPE__) cursor6) * 8)));
          cursor7 = (void *) GT_LOAD_P(void, entry2->f_1c_ptr);
          cursor6 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((u8 *) entry2) + 0xc)) & 3);
          handle6 = (void *)(__INTPTR_TYPE__) (((((*((s32 *) (((u8 *) (((void *) entry2) + 0xf)) - ((u8 *) cursor)))) << (((s32) (3 - ((s32)(__INTPTR_TYPE__) cursor))) * 8)) | (((u32)(__INTPTR_TYPE__) handle6) & (((u32) (0xffffffffull >> (((s32)(__INTPTR_TYPE__) (cursor + 1)) * 8)))))) & (((u32) (0xffffffffull << (((s32) (4 - ((s32)(__INTPTR_TYPE__) cursor6))) * 8))))) | ((*((u32 *) (((u8 *) (((u8 *) entry2) + 0xc)) - ((u8 *) cursor6)))) >> (((s32)(__INTPTR_TYPE__) cursor6) * 8)));
          cursor6 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) entry2) + 0x10)) & 3);
          handle7 = (void *)(__INTPTR_TYPE__) (((((*((s32 *) (((u8 *) (((void *) entry2) + 0x13)) - ((u8 *) cursor2)))) << (((s32) (3 - ((s32)(__INTPTR_TYPE__) cursor2))) * 8)) | (((u32)(__INTPTR_TYPE__) handle7) & (((u32) (0xffffffffull >> (((s32)(__INTPTR_TYPE__) (cursor2 + 1)) * 8)))))) & (((u32) (0xffffffffull << (((s32) (4 - ((s32)(__INTPTR_TYPE__) cursor6))) * 8))))) | ((*((u32 *) (((u8 *) (((void *) entry2) + 0x10)) - ((u8 *) cursor6)))) >> (((s32)(__INTPTR_TYPE__) cursor6) * 8)));
          cursor6 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) entry2) + 0x14)) & 3);
          handle8 = (void *)(__INTPTR_TYPE__) (((((*((s32 *) (((u8 *) (((void *) entry2) + 0x17)) - ((u8 *) cursor3)))) << (((s32) (3 - ((s32)(__INTPTR_TYPE__) cursor3))) * 8)) | (((u32)(__INTPTR_TYPE__) handle8) & (((u32) (0xffffffffull >> (((s32)(__INTPTR_TYPE__) (cursor3 + 1)) * 8)))))) & (((u32) (0xffffffffull << (((s32) (4 - ((s32)(__INTPTR_TYPE__) cursor6))) * 8))))) | ((*((u32 *) (((u8 *) (((void *) entry2) + 0x14)) - ((u8 *) cursor6)))) >> (((s32)(__INTPTR_TYPE__) cursor6) * 8)));
          cursor6 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) entry2) + 0x18)) & 3);
          handle9 = (void *)(__INTPTR_TYPE__) (((((*((s32 *) (((u8 *) (((void *) entry2) + 0x1b)) - ((u8 *) cursor4)))) << (((s32) (3 - ((s32)(__INTPTR_TYPE__) cursor4))) * 8)) | (((u32)(__INTPTR_TYPE__) handle9) & (((u32) (0xffffffffull >> (((s32)(__INTPTR_TYPE__) (cursor4 + 1)) * 8)))))) & (((u32) (0xffffffffull << (((s32) (4 - ((s32)(__INTPTR_TYPE__) cursor6))) * 8))))) | ((*((u32 *) (((u8 *) (((void *) entry2) + 0x18)) - ((u8 *) cursor6)))) >> (((s32)(__INTPTR_TYPE__) cursor6) * 8)));
          cursor6 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) & 3);
          handle2 = (void *)(__INTPTR_TYPE__) (((((*((s32 *) (((u8 *) (((u8 *) entry2) + 3)) - ((u8 *) cursor5)))) << (((s32) (3 - ((s32)(__INTPTR_TYPE__) cursor5))) * 8)) | (((u32)(__INTPTR_TYPE__) handle2) & (((u32) (0xffffffffull >> (((s32)(__INTPTR_TYPE__) (cursor5 + 1)) * 8)))))) & (((u32) (0xffffffffull << (((s32) (4 - ((s32)(__INTPTR_TYPE__) cursor6))) * 8))))) | ((*((u32 *) (((u8 *) entry2) - ((u8 *) cursor6)))) >> (((s32)(__INTPTR_TYPE__) cursor6) * 8)));
          entry3 = (void *) (offset + GT_LOAD_P(void, object->f_184_ptr1));
          GT_STORE_P(entry3->f_0_ptr1 , handle2);
          GT_STORE_P(entry3->f_1c_ptr1 , cursor7);
          GT_STORE_P(entry3->f_4_ptr1 , handle4);
          GT_STORE_P(entry3->f_8_ptr1 , handle5);
          GT_STORE_P(entry3->f_c_ptr1 , handle6);
          GT_STORE_P(entry3->f_10_ptr1 , handle7);
          GT_STORE_P(entry3->f_14_ptr1 , handle8);
          GT_STORE_P(entry3->f_18_ptr1 , handle9);
          *((u32 *) ((offset + GT_LOAD_P(void, object->f_184_ptr1)) + 8)) = 0;
          offset = offset + 0x20;
        }
        while (offset3 < ((s32) object->f_180));
      }
    }
    gen_callee_d1c61b_0008c478(frame.f_50, ((GenObj_sg2_c4_arg0_862ffb *) ((void *) object + 0x188)));
    gen_callee_a21c8c_0008c448(frame.f_50, ((GenObj_sg2_c4_arg0_862ffb *) ((void *) object + 0x190)));
    gen_callee_502e82_0008c418(frame.f_50, ((GenObj_sg2_c4_arg0_862ffb *) ((void *) object + 0x198)));
    offset = 0;
    offset3 = 0x1b0;
    entry5 = (void *) object;
    do
    {
      offset2 = gen_callee_d1ccc4_0008bf7c(frame.f_50, offset);
      if (offset2 != 0)
      {
        handle3 = gen_callee_0c0786_0035e344(8);
        gen_callee_a8e5dd_000a39ac(handle3, 0);
        GT_STORE_P(entry5->f_1a0_ptr1 , handle3);
        if (gen_callee_42a49d_0008c2ec(frame.f_50, offset, handle3) == 2)
        {
          missing = 1;
        }
        if ((((s32) object->f_1d0) < 0) && ((offset2 = gen_callee_793a87_000a1928(GT_LOAD_P(s32, entry5->f_1a0)), offset2 != 0)))
        {
          object->f_1d0 = offset;
        }
        entry = (GenObj_sg2_c4_0008ae48_ptr *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) object) + offset3);
        offset2 = 0;
        do
        {
          state = gen_callee_676ffd_0008c004(frame.f_50, offset, offset2);
          if (state != 0)
          {
            handle3 = gen_callee_0c0786_0035e344(0x30);
            gen_callee_b39473_00093b8c(handle3);
            GT_STORE_P(entry->f_0_ptr2 , (void *) handle3);
            gen_callee_0d75df_0008c330(frame.f_50, offset, offset2, handle3);
          }
          offset2 = offset2 + 1;
          entry = (void *) (((u8 *) entry) + 4);
        }
        while (offset2 != 2);
      }
      offset = offset + 1;
      offset3 = offset3 + 8;
      entry5 = ((void *) entry5) + 4;
    }
    while (offset != 4);
    if (frame.f_40 != 0)
    {
      gen_callee_e7b86d_0008c554(frame.f_50);
    }
    object->f_1d4 = 1;
    gen_callee_ca45fa_0008b3e0(frame.f_50);
    handle3 = (void *) 1;
    if (missing != 0)
    {
      /* No replay rather than one with a car the game does not have; the file stays as it is. */
      gen_callee_dd00dc_0008aa68(object);
      handle3 = 0;
    }
  }
  return handle3;
}
