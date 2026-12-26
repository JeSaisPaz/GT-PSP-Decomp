/* GT PSP EBOOT 0x0005e438 - leaf helper */
#include "gen_sg2_c2.h"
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

void gen_sg2_c2_0005e438(GenObj_sg2_c2_arg0_0b1172 *value, void *value2, GenObj_sg2_c2_arg2_b00c65 *object3)
{
  GenFrame_0005e438 frame;
  u16 word;
  u16 word2;
  u32 offset;
  u32 offset2;
  u32 offset3;
  s32 word3;
  s32 word4;
  s32 word5;
  u32 offset4;
  u32 offset5;
  u32 offset6;
  u32 word6;
  u32 word7;
  u32 word8;
  GenObj_sg2_c2_0005e438_tmp13 *entry;
  GenObj_sg2_c2_0005e438_ptr *entry2;
  void *handle;
  u32 result;
  u32 word9;
  u32 word10;
  u32 word11;
  u32 word12;
  u32 word13;
  u32 word14;
  u8 *handle2;
  u8 *handle3;
  u8 *handle4;
  GenObj_sg2_c2_0005e438_ptr5 *entry3;
  u32 *handle5;
  s32 state;
  u32 *handle6;
  handle4 = frame.f_38;
  gen_callee_282950_000a39ac(frame.f_e0, 0);
  handle2 = frame.f_98;
  do
  {
    handle3 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle2) + 0x30);
    gen_callee_03ee26_00093b8c(handle2);
    handle2 = handle3;
  }
  while (handle4 != handle3);
  gen_callee_d16528_00062510(object3->f_8, object3->f_c, frame.f_d0, frame.f_e0, frame.f_98);
  if (((s32)(__INTPTR_TYPE__) value2) < 0)
  {
    label_1:
    do
    {
      handle4 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle4) + (-0x30));
      gen_callee_dce70a_000938b4(handle4);
    }
    while (handle4 != frame.f_98);

  }
  else
  {
    entry3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value) + (((s32)(__INTPTR_TYPE__) value2) * 0x50))) + 0x4120);
    entry3->f_17 = 1;
    handle6 = (u32 *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) entry3) + 6);
    entry = GT_LOAD_P(GenObj_sg2_c2_0005e438_tmp13, object3->f_0);
    entry3->f_19 = 0;
    entry3->f_18_u8 = entry != 0;
    entry3->f_1a = 0;
    entry3->f_44 = object3->f_8;
    entry3->f_48 = object3->f_c;
    entry = GT_LOAD_P(GenObj_sg2_c2_0005e438_tmp13, object3->f_14);
    entry3->f_1e_u16 = frame.f_d0[0];
    entry3->f_24 = (s32) frame.f_c5;
    entry3->f_38 = frame.f_c0;
    entry3->f_3c = frame.f_bc;
    entry3->f_40 = frame.f_b8;
    GT_STORE_P(entry3->f_28_ptr3 , (void *) entry);
    entry3->f_1b = 0;
    entry3->f_1c = 0;
    gen_callee_49fea8_00378830(handle6, frame.f_ae, 0x10);
    gen_callee_49fea8_00378830(entry3, frame.f_b4, 4);
    entry3->f_16 = 0;
    entry = 0;
    entry2 = (void *) entry3;
    do
    {
      entry = ((void *) entry) + 1;
      entry2->f_4 = 0xff;
      entry2 = (GenObj_sg2_c2_0005e438_ptr *)(__INTPTR_TYPE__) (((s32)(__INTPTR_TYPE__) entry2) + 1);
    }
    while (entry != ((void *) 2));
    if (entry3->f_18 == '\0')
    {
      entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c2_0005e438_tmp13, value->f_3f50)->f_0_ptr1) + (entry3->f_1e * 0x188);
      gen_callee_ef422c_00059508(entry, value2);
      entry->f_15 = frame.f_cc != 0;
      result = entry3->f_40;
    }
    else
    {
      result = entry3->f_40;
    }
    handle = value2;
    gen_callee_dbd0c2_000d6a40(value->f_5ac, value2, result);
    word9 = entry3->f_38;
    word10 = entry3->f_3c;
    entry = gen_callee_9bba82_00059dd8(value, 0, (u32) word9, (u32) word10);
    entry->f_c = entry3->f_40;
    if (frame.f_cc == 0)
    {
      if (((s8) object3->f_18) != '\0')
      {
        gen_callee_bf4b42_0005cc80(value, value2, 0, 0xffffffff);
        goto label_1;
      }
      entry = GT_LOAD_P(GenObj_sg2_c2_0005e438_tmp13, object3->f_10);
      ((u32 *) frame.f_d8)[1] = -1;
      state = 1;
      if ((-1) < ((s32)(__INTPTR_TYPE__) entry))
      {
        offset = (((s32)(__INTPTR_TYPE__) entry3) + 0xdU) & 3;
        word3 = *((s32 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) entry3) + 0xdU) - offset));
        result = *handle6;
        word = entry3->f_1e_u16;
        word11 = entry3->f_24;
        word12 = entry3->f_28_u32;
        word13 = entry3->f_44;
        word14 = entry3->f_48;
        word2 = entry3->f_20;
        offset2 = (((s32)(__INTPTR_TYPE__) entry3) + 0x11U) & 3;
        word4 = *((s32 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) entry3) + 0x11U) - offset2));
        offset3 = (((s32)(__INTPTR_TYPE__) entry3) + 0x15U) & 3;
        word5 = *((s32 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) entry3) + 0x15U) - offset3));
        entry2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value) + (((s32)(__INTPTR_TYPE__) entry) * 0x50))) + 0x4120);
        offset4 = (((s32)(__INTPTR_TYPE__) entry3) + 10U) & 3;
        word6 = *((u32 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) entry3) + 10U) - offset4));
        state = 2;
        offset5 = (((s32)(__INTPTR_TYPE__) entry3) + 0xeU) & 3;
        word7 = *((u32 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) entry3) + 0xeU) - offset5));
        offset6 = (((s32)(__INTPTR_TYPE__) entry3) + 0x12U) & 3;
        word8 = *((u32 *)(__INTPTR_TYPE__) ((((s32)(__INTPTR_TYPE__) entry3) + 0x12U) - offset6));
        entry2->f_18 = entry3->f_18_u8;
        entry2->f_1e = word;
        entry2->f_24 = word11;
        entry2->f_28 = word12;
        entry2->f_44 = word13;
        entry2->f_48 = word14;
        entry2->f_20 = word2;
        entry2->f_19 = 0;
        entry2->f_1a = 0;
        entry2->f_1b = 0;
        entry2->f_6 = result;
        entry2->f_a = (((word3 << ((3 - offset) * 8)) | (word10 & (((u32) (0xffffffffull >> ((offset + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - offset4) * 8))))) | (word6 >> (offset4 * 8));
        GT_STORE_P(entry2->f_e , (void *)(__INTPTR_TYPE__) ((((word4 << ((3 - offset2) * 8)) | (((u32)(__INTPTR_TYPE__) handle) & (((u32) (0xffffffffull >> ((offset2 + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - offset5) * 8))))) | (word7 >> (offset5 * 8))));
        entry2->f_12 = (((word5 << ((3 - offset3) * 8)) | (word9 & (((u32) (0xffffffffull >> ((offset3 + 1) * 8)))))) & (((u32) (0xffffffffull << ((4 - offset6) * 8))))) | (word8 >> (offset6 * 8));
        result = entry3->f_0;
        entry2->f_16 = entry3->f_16;
        entry2->f_0 = result;
        ((u32 *) frame.f_d8)[1] = (u32)(__INTPTR_TYPE__) entry;
      }
      ((u32 *) frame.f_d8)[0] = (u32)(__INTPTR_TYPE__) value2;
      entry = gen_callee_a87bf4_000d0d9c((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(void, value->f_5ac_ptr)) + 4));
      if (entry != 0)
      {
        gen_callee_5d1a5d_000d8784(value->f_5ac, 1);
      }
      if (state != 0)
      {
        entry = 0;
        handle5 = (void *) frame.f_d8;
        do
        {
          handle = (void *) 0xffffffff;
          if (entry != 0)
          {
            handle = value2;
          }
          entry = ((void *) entry) + 1;
          gen_callee_3a61d0_0005cc80(value, *handle5, frame.f_e0, handle);
          handle5 = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle5) + 4);
        }
        while (((u32) state) != ((u32)(__INTPTR_TYPE__) entry));
      }
    }
    else
    {
      gen_callee_b87aa9_000869b8((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value) + (value->f_3e78 * 0x1c38))) + 0x608), value2, handle6, 0, 0xffffffff, 0xffffffff, 0);
    }
    do
    {
      handle4 = (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle4) + (-0x30));
      gen_callee_dce70a_000938b4(handle4);
    }
    while (handle4 != frame.f_98);
  }
  gen_callee_7ab1f8_000a3548(frame.f_e0);
  return;
}
