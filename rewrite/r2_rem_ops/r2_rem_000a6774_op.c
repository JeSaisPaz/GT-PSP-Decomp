/* GT PSP EBOOT 0x000a6774 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000a6774_op(float fvalue, float fvalue2, float fvalue3, float fvalue4, GenObj_rem_arg4_8fd964 *value5, float *object6)
{
  GenFrame_000a6774 frame;
  s8 *handle;
  u32 word;
  u32 word2;
  u32 word3;
  u32 word4;
  GenObj_rem_000a6774_fval *entry;
  GenObj_rem_000a6774_ptr2 *entry2;
  void *handle2;
  GenObj_rem_000a6774_ptr3 *entry3;
  GenObj_rem_000a6774_fval2 *entry4;
  s32 offset;
  u32 idx;
  float fvalue5;
  float fvalue6;
  if (GT_LOAD_P(GenObj_rem_000a6774_ptr3, value5->f_4c) != 0)
  {
    entry3 = GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000a6774_ptr3, value5->f_4c)->f_14_ptr1);
    if (entry3 != 0)
    {
      GT_STORE_P(frame.f_60[0] , (void *) object6);
      gen_callee_65709b_00332018(((void *) value5) + 0x5c, 0, 0x280);
      word4 = (u32) entry3->f_0;
      entry4 = (void *) (((void *) value5) + 0xdc);
      if (0 < ((s32) word4))
      {
        idx = 0;
        entry = (void *) entry4;
        entry2 = (void *) entry3;
        do
        {
          idx = idx + 1;
          entry->f_0 = GenSubF(entry2->f_4, GT_LOAD_P(float, frame.f_60[0])[0]);
          entry->f_4 = GenSubF(entry2->f_8, GT_LOAD_P(float, frame.f_60[0])[1]);
          fvalue5 = entry2->f_c;
          fvalue6 = GT_LOAD_P(float, frame.f_60[0])[2];
          entry->f_c = 1.0f;
          entry2 = ((void *) entry2) + 0x18;
          entry->f_8 = GenSubF(fvalue5, fvalue6);
          word4 = (u32) entry3->f_0;
          entry = ((void *) entry) + 0x10;
        }
        while (idx < ((u32) ((s32) word4)));
      }
      word3 = value5->f_2d8;
      word4 = word4 & 0xf;
      value5->f_2d8 = (word3 & 0xfffffff0) | word4;
      word = (((s32) entry3->f_0) & 0xfU) << 4;
      value5->f_2d8 = ((word3 & 0xffffff00) | word4) | word;
      word2 = (((s32) entry3->f_0) & 0xfU) << 8;
      value5->f_2d8 = (((word3 & 0xfffff000) | word4) | word) | word2;
      word4 = ((((word3 & 0xffff0000) | word4) | word) | word2) | ((((s32) entry3->f_1) & 0xfU) << 0xc);
      if (0 < entry3->f_1)
      {
        offset = 0;
        entry = (void *) entry4;
        entry2 = (void *) entry3;
        handle2 = ((void *) value5) + 0x1bc;
        do
        {
          entry->f_e0 = entry2->f_184;
          offset = offset + 1;
          entry->f_e4 = entry2->f_188;
          entry->f_e8 = entry2->f_18c;
          fvalue6 = entry2->f_190;
          fvalue5 = (float) gen_callee_bb4dc7_003aa7c8(handle2, frame.f_60);
          entry2 = ((void *) entry2) + 0x10;
          entry->f_ec = GenAddF(fvalue6, fvalue5);
          entry = ((void *) entry) + 16;
          handle2 = ((void *) handle2) + 0x10;
        }
        while (offset < entry3->f_1);
        word4 = (value5->f_2d8 & 0xffff0fff) | ((((s32) entry3->f_1) & 0xfU) << 0xc);
      }
      value5->f_2d8 = word4;
      word = (((s32) entry3->f_1) & 0xfU) << 0x10;
      value5->f_2d8 = (word4 & 0xfff0ffff) | word;
      if (entry3->f_2 < 1)
      {
        word4 = ((word4 & 0xfe00ffff) | word) | ((((s32) entry3->f_2) & 0x1fU) << 0x14);
      }
      else
      {
        idx = 0;
        entry2 = (void *) entry3;
        do
        {
          idx = idx + 1;
          entry4->f_1c0 = entry2->f_244;
          handle = ((void *) entry2) + 0x245;
          entry2 = ((void *) entry2) + 2;
          entry4->f_1c1 = *handle;
          entry4 = (GenObj_rem_000a6774_fval2 *) (((u8 *) entry4) + 2);
        }
        while (((s32) idx) < ((s32) entry3->f_2));
        word4 = (value5->f_2d8 & 0xfe0fffff) | ((((s32) entry3->f_2) & 0x1fU) << 0x14);
      }
      value5->f_2d8 = word4;
      value5->f_2d8 = (word4 & 0xc1ffffff) | ((((s32) entry3->f_2) & 0x1fU) << 0x19);
      value5->f_2d4 = entry3->f_294;
      value5->f_27c = GenSubF(entry3->f_27c, GT_LOAD_P(float, frame.f_60[0])[0]);
      value5->f_280 = GenSubF(entry3->f_280, GT_LOAD_P(float, frame.f_60[0])[1]);
      fvalue5 = GT_LOAD_P(float, frame.f_60[0])[2];
      fvalue6 = entry3->f_284;
      value5->f_288 = 0x3f800000;
      value5->f_284 = GenSubF(fvalue6, fvalue5);
      value5->f_28c = GenSubF(entry3->f_288, GT_LOAD_P(float, frame.f_60[0])[0]);
      value5->f_290 = GenSubF(entry3->f_28c, GT_LOAD_P(float, frame.f_60[0])[1]);
      fvalue5 = GT_LOAD_P(float, frame.f_60[0])[2];
      fvalue6 = entry3->f_290;
      value5->f_298 = 0x3f800000;
      value5->f_294 = GenSubF(fvalue6, fvalue5);
      gen_callee_d457ab_003aa824(((void *) value5) + 0x5c, ((void *) value5) + 0x27c);
      gen_callee_d457ab_003aa824(((void *) value5) + 0x6c, ((void *) value5) + 0x28c);
      value5->f_7c = value5->f_2d4;
      frame.f_68[0] = 0;
      frame.f_6c = 0;
      frame.f_70 = 0;
      gen_callee_554574_003aa7a0(((void *) value5) + 0x80, frame.f_68, &frame.f_6c, &frame.f_70);
      value5->f_c4 = 0x3f000000;
      value5->f_c8 = 0x3d4ccccd;
      value5->f_c0 = 0x3f000000;
      value5->f_da = 1;
      value5->f_b4 = GenDivF(1.0f, fvalue4);
      value5->f_bc = GenDivF(1.0f, fvalue);
      value5->f_8c = GenDivF(1.0f, fvalue2);
      value5->f_a0 = GenDivF(1.0f, fvalue3);
      value5->f_80 = GT_LOAD_P(float, frame.f_60[0])[0];
      value5->f_84 = GT_LOAD_P(float, frame.f_60[0])[1];
      fvalue5 = GT_LOAD_P(float, frame.f_60[0])[2];
      value5->f_2dc = 1;
      value5->f_88 = fvalue5;
      return 1;
    }
  }
  return 0;
}
